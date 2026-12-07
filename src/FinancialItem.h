// ============================================================================
//  FinancialItem.h
//  The ROOT of our class hierarchy.
//
//  OOP pillars shown here:
//   [ABSTRACTION]   FinancialItem is an abstract class (it has pure virtual
//                   functions), so nobody can create a plain "FinancialItem".
//                   It only describes WHAT every money item must be able to do.
//   [ENCAPSULATION] The name is private. Outside code can read it through
//                   getName() but cannot change it directly.
// ============================================================================
#pragma once

#include <stdexcept>
#include <string>

class FinancialItem {
private:
    std::string name;   // [ENCAPSULATION] hidden data

public:
    explicit FinancialItem(const std::string& itemName) : name(itemName) {}

    // A virtual destructor is required when we delete derived objects
    // through a base-class pointer (we do that with std::unique_ptr).
    virtual ~FinancialItem() = default;

    const std::string& getName() const { return name; }

    // ---- [ABSTRACTION] pure virtual functions: "= 0" means "no body here,
    //      every child class MUST write its own version" ----
    virtual double getAmount() const = 0;       // money value in BDT
    virtual std::string getType() const = 0;    // "Asset" or "Liability"
    virtual std::string getCategory() const = 0;// "Gold", "Cash", "Debt"...

    // Normal virtual function with a default body; children MAY override it.
    virtual std::string details() const { return ""; }

protected:
    // Shared validation helper for all children.
    // [ENCAPSULATION] no object is allowed to hold a negative amount.
    static double requireNonNegative(double value, const std::string& field) {
        if (value < 0) {
            throw std::invalid_argument(field + " cannot be negative.");
        }
        return value;
    }
};
