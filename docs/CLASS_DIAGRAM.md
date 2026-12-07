# Class Diagram: Zakat Calculator

(GitHub/VS Code renders the Mermaid diagram below. A plain-text version follows it.)

```mermaid
classDiagram
    class FinancialItem {
        <<abstract>>
        -string name
        +getName() string
        +getAmount()* double
        +getType()* string
        +getCategory()* string
        +details() string
        #requireNonNegative(double, string)$ double
    }
    class Asset {
        <<abstract>>
        +getType() string
        +isZakatable() bool
    }
    class PreciousMetal {
        <<abstract>>
        -double weightGrams
        -double pricePerGram
        +setWeightGrams(double)
        +setPricePerGram(double)
        +getAmount() double
        +bhoriToGram(double)$ double
    }
    class MonetaryAsset {
        -double amount
        +setAmount(double)
        +getAmount() double
    }
    class Liability {
        -double amount
        -string category
        +getAmount() double
    }
    class Receivable {
        -bool recoverable
        +isZakatable() bool
    }
    class PersonalProperty {
        +isZakatable() bool  «always false»
    }
    class NisabRule {
        <<abstract>>
        -double pricePerGram
        +requiredGrams()* double
        +metalName()* string
        +threshold() double
    }
    class ZakatCalculator {
        -vector~unique_ptr~Asset~~ assets
        -vector~Liability~ liabilities
        -unique_ptr~NisabRule~ nisabRule
        -bool hawlCompleted
        +ZAKAT_RATE$ = 0.025
        +addAsset(unique_ptr~Asset~)
        +addLiability(Liability)
        +setNisabRule(unique_ptr~NisabRule~)
        +calculate() ZakatResult
    }
    class ZakatResult {
        -double netWealth
        -double zakatPayable
        -bool eligible
        +toJson() string
        +operator<<()
    }
    class HttpServer {
        -int port
        -socket_t listener
        -map routes
        +get(path, handler)
        +post(path, handler)
        +start() bool
        +run()
    }
    class FormData {
        -map fields
        +get(key) string
        +getNumber(key, label) double
    }

    FinancialItem <|-- Asset
    FinancialItem <|-- Liability
    Asset <|-- PreciousMetal
    Asset <|-- MonetaryAsset
    PreciousMetal <|-- Gold
    PreciousMetal <|-- Silver
    MonetaryAsset <|-- Cash
    MonetaryAsset <|-- BankBalance
    MonetaryAsset <|-- BusinessInventory
    MonetaryAsset <|-- Investment
    MonetaryAsset <|-- Receivable
    MonetaryAsset <|-- PersonalProperty
    NisabRule <|-- GoldNisab
    NisabRule <|-- SilverNisab

    ZakatCalculator o-- Asset : has many
    ZakatCalculator o-- Liability : has many
    ZakatCalculator o-- NisabRule : has one
    ZakatCalculator ..> ZakatResult : creates
```

## Plain-text version

```
                         ┌──────────────────┐
                         │  FinancialItem   │  <<abstract>>
                         │ - name           │
                         │ + getAmount() = 0│
                         └────────┬─────────┘
                    ┌─────────────┴──────────────┐
              ┌─────┴─────┐                ┌─────┴─────┐
              │   Asset   │ <<abstract>>   │ Liability │
              │isZakatable│                └───────────┘
              └─────┬─────┘
        ┌───────────┴─────────────┐
 ┌──────┴────────┐        ┌───────┴───────┐
 │ PreciousMetal │        │ MonetaryAsset │
 │ weight x price│        │   amount      │
 └──────┬────────┘        └───────┬───────┘
   ┌────┴────┐     ┌──────┬───────┼────────┬───────────┬──────────────────┐
  Gold    Silver  Cash  BankBal. Business Investment Receivable  PersonalProperty
                                                     (maybe)     (never zakatable)

 ┌─────────────┐
 │ NisabRule   │ <<abstract>>        ZakatCalculator ◇── many Asset*
 └──┬───────┬──┘                                     ◇── many Liability
 GoldNisab SilverNisab                               ◇── one  NisabRule*
 87.48 g   612.36 g                                  ──▶ creates ZakatResult
```
