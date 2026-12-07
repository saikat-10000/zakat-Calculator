// ============================================================================
//  ZakatCalculator.h
//  The "brain" of the project.
//
//  ZakatCalculator HAS-A list of assets, a list of liabilities and a nisab
//  rule (this is called COMPOSITION). It works only with the abstract types
//  Asset / Liability / NisabRule - that is POLYMORPHISM in action.
//
//  ZakatResult is the answer object. All its data is private and read only
//  through getters [ENCAPSULATION]. Only ZakatCalculator (a friend) can fill it.
// ============================================================================
#pragma once

#include "Assets.h"
#include "Liability.h"
#include "NisabRule.h"

#include <memory>
#include <ostream>
#include <string>
#include <vector>

// One row of the breakdown table shown in the GUI.
struct LineItem {
    std::string type;       // Asset / Liability
    std::string category;   // Gold, Cash, ...
    std::string name;
    std::string details;
    double amount;
    bool counted;           // included in zakat calculation?
};

class ZakatResult {
private:
    double totalZakatable = 0;
    double totalExempt = 0;
    double totalLiabilities = 0;
    double netWealth = 0;
    double nisabThreshold = 0;
    double nisabGrams = 0;
    std::string nisabMetal;
    bool hawlCompleted = false;
    bool eligible = false;
    double zakatPayable = 0;
    std::string message;
    std::vector<LineItem> items;

    friend class ZakatCalculator;   // only the calculator may write results

public:
    double getTotalZakatable() const { return totalZakatable; }
    double getTotalExempt() const { return totalExempt; }
    double getTotalLiabilities() const { return totalLiabilities; }
    double getNetWealth() const { return netWealth; }
    double getNisabThreshold() const { return nisabThreshold; }
    bool isEligible() const { return eligible; }
    double getZakatPayable() const { return zakatPayable; }
    const std::string& getMessage() const { return message; }
    const std::vector<LineItem>& getItems() const { return items; }

    std::string toJson() const;   // for sending to the web page

    // [POLYMORPHISM - compile time] operator overloading:
    // lets us write   std::cout << result;
    friend std::ostream& operator<<(std::ostream& os, const ZakatResult& r);
};

class ZakatCalculator {
private:
    std::vector<std::unique_ptr<Asset>> assets;   // base-class pointers!
    std::vector<Liability> liabilities;
    std::unique_ptr<NisabRule> nisabRule;
    bool hawlCompleted = false;   // has one lunar year passed?

public:
    static constexpr double ZAKAT_RATE = 0.025;   // 2.5 %

    void addAsset(std::unique_ptr<Asset> asset);
    void addLiability(const Liability& liability);
    void setNisabRule(std::unique_ptr<NisabRule> rule);
    void setHawlCompleted(bool completed) { hawlCompleted = completed; }

    std::size_t assetCount() const { return assets.size(); }

    ZakatResult calculate() const;
};
