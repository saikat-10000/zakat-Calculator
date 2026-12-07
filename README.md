# Zakat Calculator (C++ OOP, Web-based GUI)

A zakat calculator written in **C++17** using the four pillars of OOP
(Abstraction, Encapsulation, Inheritance, Polymorphism). The program starts
its own small web server, so the GUI opens in the browser and looks like a
website. **All calculation is done in C++.**

> 📘 **The full Bangla guide (setup, OOP explanation, presentation script,
> viva questions) is in [`docs/GUIDE_BANGLA.md`](docs/GUIDE_BANGLA.md).**

## Quick start

**Windows:** install g++ (MSYS2 or Code::Blocks with MinGW), then double-click **`build.bat`**.
The browser opens at http://localhost:8080.

**Linux / macOS:** `./build.sh`

Manual build:
```
g++ -std=c++17 -O2 src/main.cpp src/Assets.cpp src/ZakatCalculator.cpp src/FormData.cpp src/HttpServer.cpp -o ZakatCalculator -lws2_32 -static   # Windows
g++ -std=c++17 -O2 src/*.cpp -o ZakatCalculator -pthread                                                                                       # Linux/Mac
```

## Put it live on the internet
GitHub Pages cannot run C++, so the code goes on **GitHub** and runs on **Render.com** (free) using the included `Dockerfile`.
Step-by-step Bangla guide: [`docs/DEPLOY_BANGLA.md`](docs/DEPLOY_BANGLA.md).

## Features
- Gold & silver in **gram or bhori**, plus cash, bank/bKash, business goods, investments and money lent
- Liabilities are deducted; personal-use property is shown but exempt
- Gold (87.48 g) or Silver (612.36 g) nisab, hawl (one lunar year) check
- 2.5% zakat, detailed breakdown, print / save as PDF
- Input validation both in the browser and in C++ (exceptions)

## OOP map
| Pillar | Where |
|---|---|
| Abstraction | `FinancialItem`, `Asset`, `PreciousMetal`, `NisabRule` (pure virtual functions); `HttpServer` hides sockets |
| Encapsulation | private data + validated setters (`Assets.cpp`), `ZakatResult` read-only getters |
| Inheritance | `FinancialItem → Asset → PreciousMetal → Gold/Silver`, `MonetaryAsset → Cash, BankBalance, ...` |
| Polymorphism | `ZakatCalculator::calculate()` loops over `unique_ptr<Asset>`; `GoldNisab`/`SilverNisab`; `operator<<` |

See [`docs/CLASS_DIAGRAM.md`](docs/CLASS_DIAGRAM.md).
