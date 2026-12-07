// ============================================================================
//  ZakatCalculator.cpp - the zakat logic
//
//  Steps:
//   1. Add up every ZAKATABLE asset                (polymorphic calls)
//   2. Subtract liabilities (debts due now)
//   3. Net wealth = assets - liabilities
//   4. Compare with nisab (gold or silver standard)
//   5. If net >= nisab AND one lunar year passed  ->  zakat = 2.5 % of net
// ============================================================================
#include "ZakatCalculator.h"
#include "Json.h"

#include <iomanip>
#include <sstream>

void ZakatCalculator::addAsset(std::unique_ptr<Asset> asset) {
    if (asset) assets.push_back(std::move(asset));
}

void ZakatCalculator::addLiability(const Liability& liability) {
    liabilities.push_back(liability);
}

void ZakatCalculator::setNisabRule(std::unique_ptr<NisabRule> rule) {
    nisabRule = std::move(rule);
}

ZakatResult ZakatCalculator::calculate() const {
    if (!nisabRule) {
        throw std::invalid_argument("Nisab rule is not set.");
    }
    if (nisabRule->getPricePerGram() <= 0) {
        throw std::invalid_argument("Please enter today's " + nisabRule->metalName() +
                                    " price - it is needed to find the nisab.");
    }

    ZakatResult r;

    // ---- 1. Assets: ONE loop handles every kind of asset. ----
    // [POLYMORPHISM] a->getAmount() / a->isZakatable() call the version
    // belonging to the real object (Gold, Cash, Receivable, ...).
    for (const auto& a : assets) {
        const bool counted = a->isZakatable();
        if (counted) r.totalZakatable += a->getAmount();
        else         r.totalExempt    += a->getAmount();

        r.items.push_back({a->getType(), a->getCategory(), a->getName(),
                           a->details(), a->getAmount(), counted});
    }

    // ---- 2. Liabilities ----
    for (const auto& l : liabilities) {
        r.totalLiabilities += l.getAmount();
        r.items.push_back({l.getType(), l.getCategory(), l.getName(),
                           l.details(), l.getAmount(), true});
    }

    // ---- 3. Net wealth (never below zero) ----
    r.netWealth = r.totalZakatable - r.totalLiabilities;
    if (r.netWealth < 0) r.netWealth = 0;

    // ---- 4. Nisab ----
    r.nisabMetal = nisabRule->metalName();
    r.nisabGrams = nisabRule->requiredGrams();
    r.nisabThreshold = nisabRule->threshold();
    r.hawlCompleted = hawlCompleted;

    // ---- 5. Decision ----
    const bool aboveNisab = r.netWealth >= r.nisabThreshold;
    r.eligible = aboveNisab && hawlCompleted;
    r.zakatPayable = r.eligible ? r.netWealth * ZAKAT_RATE : 0.0;

    if (r.eligible) {
        r.message = "Zakat is obligatory on you. Pay 2.5% of your net zakatable wealth.";
    } else if (!aboveNisab) {
        r.message = "Your net wealth is below the nisab, so zakat is NOT obligatory this year.";
    } else {
        r.message = "Your wealth reached nisab, but one lunar year (hawl) has not passed yet. "
                    "Zakat becomes due when it completes.";
    }
    return r;
}

// ---------------------------------------------------------------------------
std::string ZakatResult::toJson() const {
    std::ostringstream o;
    o << "{\"ok\":true"
      << ",\"currency\":\"BDT\""
      << ",\"totalZakatable\":" << Json::number(totalZakatable)
      << ",\"totalExempt\":" << Json::number(totalExempt)
      << ",\"totalLiabilities\":" << Json::number(totalLiabilities)
      << ",\"netWealth\":" << Json::number(netWealth)
      << ",\"nisabMetal\":" << Json::quote(nisabMetal)
      << ",\"nisabGrams\":" << Json::number(nisabGrams)
      << ",\"nisabThreshold\":" << Json::number(nisabThreshold)
      << ",\"hawlCompleted\":" << (hawlCompleted ? "true" : "false")
      << ",\"eligible\":" << (eligible ? "true" : "false")
      << ",\"zakatRate\":" << Json::number(ZakatCalculator::ZAKAT_RATE * 100)
      << ",\"zakatPayable\":" << Json::number(zakatPayable)
      << ",\"message\":" << Json::quote(message)
      << ",\"items\":[";
    for (std::size_t i = 0; i < items.size(); ++i) {
        const LineItem& it = items[i];
        if (i) o << ',';
        o << "{\"type\":" << Json::quote(it.type)
          << ",\"category\":" << Json::quote(it.category)
          << ",\"name\":" << Json::quote(it.name)
          << ",\"details\":" << Json::quote(it.details)
          << ",\"amount\":" << Json::number(it.amount)
          << ",\"counted\":" << (it.counted ? "true" : "false") << '}';
    }
    o << "]}";
    return o.str();
}

std::ostream& operator<<(std::ostream& os, const ZakatResult& r) {
    os << std::fixed << std::setprecision(2)
       << "  Zakatable assets : " << r.totalZakatable << " BDT\n"
       << "  Liabilities      : " << r.totalLiabilities << " BDT\n"
       << "  Net wealth       : " << r.netWealth << " BDT\n"
       << "  Nisab (" << r.nisabMetal << ")   : " << r.nisabThreshold << " BDT\n"
       << "  Zakat payable    : " << r.zakatPayable << " BDT\n"
       << "  " << r.message << '\n';
    return os;
}
