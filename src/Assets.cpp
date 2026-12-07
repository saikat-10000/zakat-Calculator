// ============================================================================
//  Assets.cpp - bodies of the functions declared in Assets.h
// ============================================================================
#include "Assets.h"

#include <iomanip>
#include <sstream>

// ---------------- PreciousMetal ----------------
PreciousMetal::PreciousMetal(const std::string& name, double weight, double price)
    : Asset(name), weightGrams(0), pricePerGram(0) {
    // Use the setters so the same validation runs everywhere.
    setWeightGrams(weight);
    setPricePerGram(price);
}

void PreciousMetal::setWeightGrams(double grams) {
    weightGrams = requireNonNegative(grams, getName() + " weight");
}

void PreciousMetal::setPricePerGram(double price) {
    pricePerGram = requireNonNegative(price, getName() + " price");
}

std::string PreciousMetal::details() const {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2)
        << weightGrams << " g  x  " << pricePerGram << " BDT/g";
    return out.str();
}

// ---------------- MonetaryAsset ----------------
MonetaryAsset::MonetaryAsset(const std::string& name, double value)
    : Asset(name), amount(0) {
    setAmount(value);
}

void MonetaryAsset::setAmount(double value) {
    amount = requireNonNegative(value, getName());
}
