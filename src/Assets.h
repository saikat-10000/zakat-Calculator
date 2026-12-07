// ============================================================================
//  Assets.h
//  Every kind of wealth a person can own.
//
//  Class tree (INHERITANCE):
//
//      FinancialItem            (abstract)
//         └── Asset             (abstract)
//              ├── PreciousMetal (abstract)  weight x price
//              │     ├── Gold
//              │     └── Silver
//              ├── MonetaryAsset             a plain money amount
//              │     ├── Cash
//              │     ├── BankBalance
//              │     ├── BusinessInventory
//              │     ├── Investment
//              │     ├── Receivable          (zakatable only if recoverable)
//              │     └── PersonalProperty    (NEVER zakatable)
//
//  [POLYMORPHISM] getAmount(), getCategory(), details() and isZakatable()
//  behave differently for each class, but the calculator calls them all
//  in the same way through an Asset pointer.
// ============================================================================
#pragma once

#include "FinancialItem.h"

// ----------------------------------------------------------------------------
// Asset: anything a person OWNS.
// ----------------------------------------------------------------------------
class Asset : public FinancialItem {
public:
    using FinancialItem::FinancialItem;   // reuse the parent constructor

    std::string getType() const override { return "Asset"; }

    // By default every asset is zakatable. Some children change this.
    virtual bool isZakatable() const { return true; }
};

// ----------------------------------------------------------------------------
// PreciousMetal: value = weight (gram) x price per gram.
// Still abstract, because it does not say WHICH metal (no getCategory()).
// ----------------------------------------------------------------------------
class PreciousMetal : public Asset {
private:
    double weightGrams;    // [ENCAPSULATION]
    double pricePerGram;   // [ENCAPSULATION]

public:
    static constexpr double GRAMS_PER_BHORI = 11.664;   // 1 bhori/vori/tola

    PreciousMetal(const std::string& name, double weight, double price);

    // Getters / setters with validation
    double getWeightGrams() const { return weightGrams; }
    double getPricePerGram() const { return pricePerGram; }
    void setWeightGrams(double grams);
    void setPricePerGram(double price);

    double getAmount() const override { return weightGrams * pricePerGram; }
    std::string details() const override;

    static double bhoriToGram(double bhori) { return bhori * GRAMS_PER_BHORI; }
};

class Gold : public PreciousMetal {
public:
    using PreciousMetal::PreciousMetal;
    std::string getCategory() const override { return "Gold"; }
};

class Silver : public PreciousMetal {
public:
    using PreciousMetal::PreciousMetal;
    std::string getCategory() const override { return "Silver"; }
};

// ----------------------------------------------------------------------------
// MonetaryAsset: an asset that is simply an amount of money.
// ----------------------------------------------------------------------------
class MonetaryAsset : public Asset {
private:
    double amount;   // [ENCAPSULATION]

public:
    MonetaryAsset(const std::string& name, double value);

    double getAmount() const override { return amount; }
    void setAmount(double value);
};

class Cash : public MonetaryAsset {
public:
    using MonetaryAsset::MonetaryAsset;
    std::string getCategory() const override { return "Cash in Hand"; }
};

class BankBalance : public MonetaryAsset {
public:
    using MonetaryAsset::MonetaryAsset;
    std::string getCategory() const override { return "Bank / Mobile Banking"; }
};

class BusinessInventory : public MonetaryAsset {
public:
    using MonetaryAsset::MonetaryAsset;
    std::string getCategory() const override { return "Business Goods"; }
    std::string details() const override { return "Valued at current selling price"; }
};

class Investment : public MonetaryAsset {
public:
    using MonetaryAsset::MonetaryAsset;
    std::string getCategory() const override { return "Investments / Savings"; }
    std::string details() const override { return "Shares, DPS, FDR, Sanchayapatra"; }
};

// Money that other people owe you.
// [POLYMORPHISM] overrides isZakatable(): bad debts are not counted.
class Receivable : public MonetaryAsset {
private:
    bool recoverable;

public:
    Receivable(const std::string& name, double value, bool isRecoverable)
        : MonetaryAsset(name, value), recoverable(isRecoverable) {}

    std::string getCategory() const override { return "Money Lent (Receivable)"; }
    bool isZakatable() const override { return recoverable; }
    std::string details() const override {
        return recoverable ? "Expected to be repaid" : "Doubtful - not counted";
    }
};

// House you live in, your car, furniture... (personal use).
// [POLYMORPHISM] overrides isZakatable() to ALWAYS return false.
class PersonalProperty : public MonetaryAsset {
public:
    using MonetaryAsset::MonetaryAsset;
    std::string getCategory() const override { return "Personal Use Property"; }
    bool isZakatable() const override { return false; }
    std::string details() const override { return "Exempt from zakat"; }
};
