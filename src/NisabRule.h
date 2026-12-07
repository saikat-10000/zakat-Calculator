// ============================================================================
//  NisabRule.h
//  Nisab = the minimum wealth a Muslim must have before zakat becomes due.
//    * Gold standard  : 7.5 bhori  = 87.48 g of gold
//    * Silver standard: 52.5 bhori = 612.36 g of silver
//
//  [ABSTRACTION]  NisabRule is abstract: it does not know the metal.
//  [POLYMORPHISM] The calculator holds a NisabRule pointer and calls
//                 threshold(). It does not care whether the real object is
//                 GoldNisab or SilverNisab - the right version runs.
// ============================================================================
#pragma once

#include <stdexcept>
#include <string>

class NisabRule {
private:
    double pricePerGram;   // [ENCAPSULATION] today's market price of the metal

public:
    explicit NisabRule(double price) : pricePerGram(price) {
        if (price < 0) throw std::invalid_argument("Metal price cannot be negative.");
    }
    virtual ~NisabRule() = default;

    virtual double requiredGrams() const = 0;      // pure virtual
    virtual std::string metalName() const = 0;     // pure virtual

    double getPricePerGram() const { return pricePerGram; }

    // Same formula for every metal; only requiredGrams() changes.
    double threshold() const { return requiredGrams() * pricePerGram; }
};

class GoldNisab : public NisabRule {
public:
    using NisabRule::NisabRule;
    double requiredGrams() const override { return 87.48; }
    std::string metalName() const override { return "Gold"; }
};

class SilverNisab : public NisabRule {
public:
    using NisabRule::NisabRule;
    double requiredGrams() const override { return 612.36; }
    std::string metalName() const override { return "Silver"; }
};
