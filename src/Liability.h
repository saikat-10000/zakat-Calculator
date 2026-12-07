// ============================================================================
//  Liability.h
//  Money the person OWES right now. It is subtracted from total wealth.
//
//  [INHERITANCE]   Liability is-a FinancialItem.
//  [ENCAPSULATION] amount and category are private, validated in the setter.
// ============================================================================
#pragma once

#include "FinancialItem.h"

class Liability : public FinancialItem {
private:
    double amount;
    std::string category;

public:
    Liability(const std::string& name, const std::string& category, double value)
        : FinancialItem(name), amount(0), category(category) {
        setAmount(value);
    }

    double getAmount() const override { return amount; }
    std::string getType() const override { return "Liability"; }
    std::string getCategory() const override { return category; }
    std::string details() const override { return "Deducted from wealth"; }

    void setAmount(double value) {
        amount = requireNonNegative(value, getName());
    }
};
