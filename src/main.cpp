// ============================================================================
//  main.cpp - the program starts here.
//
//  1. Starts the small web server on http://localhost:8080
//  2. Opens the browser automatically (this is our GUI)
//  3. When the user presses "Calculate", the browser sends the form here,
//     we build a ZakatCalculator from it and send the result back as JSON.
// ============================================================================
#include "Assets.h"
#include "FormData.h"
#include "HttpServer.h"
#include "Json.h"
#include "NisabRule.h"
#include "ZakatCalculator.h"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

namespace {

const int DEFAULT_PORT = 8080;

// Look for the "web" folder next to where the program is started.
std::string readWebFile(const std::string& fileName) {
    const char* folders[] = {"web/", "../web/", "../../web/"};
    for (const char* folder : folders) {
        std::ifstream file(std::string(folder) + fileName, std::ios::binary);
        if (file) {
            std::ostringstream content;
            content << file.rdbuf();
            return content.str();
        }
    }
    throw std::runtime_error("Could not find web/" + fileName +
                             ". Run the program from the ZakatCalculator folder.");
}

HttpServer::Handler serveFile(const std::string& fileName, const std::string& type) {
    return [fileName, type](const HttpRequest&) {
        return HttpResponse{200, type, readWebFile(fileName)};
    };
}

// Turn the web form into objects. Notice how different CLASSES are created,
// but the calculator receives them all as the same base type: Asset.
ZakatCalculator buildCalculator(const FormData& form) {
    const bool inBhori = form.get("unit") == "bhori";
    auto toGrams   = [&](double w) { return inBhori ? PreciousMetal::bhoriToGram(w) : w; };
    auto toPerGram = [&](double p) { return inBhori ? p / PreciousMetal::GRAMS_PER_BHORI : p; };

    const double goldPrice   = toPerGram(form.getNumber("goldPrice", "Gold price"));
    const double silverPrice = toPerGram(form.getNumber("silverPrice", "Silver price"));
    const double goldWeight   = toGrams(form.getNumber("goldWeight", "Gold weight"));
    const double silverWeight = toGrams(form.getNumber("silverWeight", "Silver weight"));

    ZakatCalculator calc;

    if (goldWeight != 0)
        calc.addAsset(std::make_unique<Gold>("Gold (jewellery, coins, bars)", goldWeight, goldPrice));
    if (silverWeight != 0)
        calc.addAsset(std::make_unique<Silver>("Silver (jewellery, utensils)", silverWeight, silverPrice));

    // Helper: only add an asset when the user typed an amount.
    auto money = [&](const char* key, const char* label) { return form.getNumber(key, label); };

    double v;
    if ((v = money("cash", "Cash in hand")) != 0)
        calc.addAsset(std::make_unique<Cash>("Cash in hand", v));
    if ((v = money("bank", "Bank balance")) != 0)
        calc.addAsset(std::make_unique<BankBalance>("Bank & bKash/Nagad balance", v));
    if ((v = money("business", "Business goods")) != 0)
        calc.addAsset(std::make_unique<BusinessInventory>("Business stock / goods for sale", v));
    if ((v = money("investment", "Investments")) != 0)
        calc.addAsset(std::make_unique<Investment>("Shares & savings", v));
    if ((v = money("receivable", "Money lent")) != 0)
        calc.addAsset(std::make_unique<Receivable>("Money lent to others", v,
                                                   form.get("receivableRecoverable") == "yes"));
    if ((v = money("personal", "Personal property")) != 0)
        calc.addAsset(std::make_unique<PersonalProperty>("Home, car, furniture (own use)", v));

    if ((v = money("debts", "Debts")) != 0)
        calc.addLiability(Liability("Loans to repay now", "Debt", v));
    if ((v = money("bills", "Unpaid bills")) != 0)
        calc.addLiability(Liability("Unpaid bills, rent, salaries", "Bills Payable", v));

    // [POLYMORPHISM] choose which nisab rule object to use at run time.
    if (form.get("nisab") == "gold")
        calc.setNisabRule(std::make_unique<GoldNisab>(goldPrice));
    else
        calc.setNisabRule(std::make_unique<SilverNisab>(silverPrice));

    calc.setHawlCompleted(form.get("hawl") == "yes");
    return calc;
}

void openBrowser(const std::string& url) {
#if defined(_WIN32)
    std::system(("start \"\" \"" + url + "\"").c_str());
#elif defined(__APPLE__)
    std::system(("open \"" + url + "\"").c_str());
#else
    if (std::system(("xdg-open \"" + url + "\" >/dev/null 2>&1 &").c_str()) != 0) {}
#endif
}

}  // namespace

int main(int argc, char* argv[]) {
    // On a cloud host (Render, Railway...) the host gives us a PORT number.
    // If PORT exists we are "live on the internet"; otherwise we run locally.
    const char* envPort = std::getenv("PORT");
    const bool onCloud = envPort != nullptr && std::atoi(envPort) > 0;
    const int PORT = onCloud ? std::atoi(envPort) : DEFAULT_PORT;

    HttpServer server(PORT, onCloud);

    // ---- pages of the GUI ----
    server.get("/",           serveFile("index.html", "text/html; charset=utf-8"));
    server.get("/index.html", serveFile("index.html", "text/html; charset=utf-8"));
    server.get("/style.css",  serveFile("style.css",  "text/css; charset=utf-8"));
    server.get("/app.js",     serveFile("app.js",     "application/javascript; charset=utf-8"));

    // ---- the calculation API ----
    server.post("/api/calculate", [](const HttpRequest& req) {
        FormData form(req.body);
        ZakatCalculator calculator = buildCalculator(form);
        ZakatResult result = calculator.calculate();

        std::cout << "\n[New calculation]\n" << result << std::flush;   // uses operator<<
        return HttpResponse{200, "application/json", result.toJson()};
    });

    if (!server.start()) {
        std::cerr << "ERROR: could not open port " << PORT
                  << ". Is the program already running? Close it and try again.\n";
        return 1;
    }

    const std::string url = "http://localhost:" + std::to_string(PORT);
    std::cout << "==============================================\n"
              << "   ZAKAT CALCULATOR (C++ OOP) is running\n"
              << "   Open in your browser: " << url << "\n"
              << "   Close this window to stop the program.\n"
              << "==============================================\n";

    const bool noBrowser = onCloud || (argc > 1 && std::string(argv[1]) == "--no-browser");
    if (!noBrowser) openBrowser(url);

    server.run();
    return 0;
}
