// Loan Approval Predictor - C++ backend
// Serves the website (../frontend) and a /predict API on http://localhost:8080
#include "httplib.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// ---------- The "AI" part: a tiny logistic-regression style model ----------
// The weights below are hand-picked for learning/demo purposes.
// In a real project you would train them on a dataset.
struct Result {
    double probability;   // 0.0 to 1.0
    bool approved;
    double emi;           // estimated monthly instalment
    double dti;           // debt-to-income ratio
    std::vector<std::string> reasons;
};

double sigmoid(double z) { return 1.0 / (1.0 + std::exp(-z)); }

// Monthly instalment for a loan (assumed 10% yearly interest)
double calculateEmi(double amount, int months) {
    double r = 0.10 / 12.0;
    return amount * r * std::pow(1 + r, months) / (std::pow(1 + r, months) - 1);
}

Result predict(double income, double loan, int months, int credit,
               double years, double existingEmi) {
    Result res;
    res.emi = calculateEmi(loan, months);
    res.dti = (existingEmi + res.emi) / income;
    double loanRatio = loan / (income * 12.0);   // loan vs yearly income

    double z = 2.0
             + 0.012 * (credit - 650)
             - 7.0 * res.dti
             + 0.12 * std::min(years, 10.0)
             - 0.4 * loanRatio;

    res.probability = sigmoid(z);
    res.approved = res.probability >= 0.5;

    // Simple explanations to show the user
    if (credit >= 750) res.reasons.push_back("Excellent credit score helps your chances.");
    else if (credit < 600) res.reasons.push_back("Low credit score reduces your chances.");
    if (res.dti > 0.5) res.reasons.push_back("Your EMIs would take more than 50% of your income.");
    else if (res.dti < 0.3) res.reasons.push_back("Your monthly EMI burden is comfortable.");
    if (loanRatio > 2.0) res.reasons.push_back("Loan amount is very high compared to your yearly income.");
    if (years < 2) res.reasons.push_back("Short work history lowers confidence.");
    else if (years >= 5) res.reasons.push_back("Stable work history improves your chances.");
    return res;
}

std::string escapeJson(const std::string &s) {
    std::string out;
    for (char c : s) { if (c == '"' || c == '\\') out += '\\'; out += c; }
    return out;
}

double getNum(const httplib::Request &req, const std::string &key) {
    return req.has_param(key) ? std::stod(req.get_param_value(key)) : 0.0;
}

int main() {
    httplib::Server server;

    // Serves index.html, style.css, script.js from the frontend folder
    if (!server.set_mount_point("/", "../frontend") &&
        !server.set_mount_point("/", "./frontend")) {
        std::cout << "Could not find the frontend folder!\n";
        return 1;
    }

    server.Post("/predict", [](const httplib::Request &req, httplib::Response &res) {
        try {
            double income  = getNum(req, "income");
            double loan    = getNum(req, "loan");
            int months     = (int)getNum(req, "months");
            int credit     = (int)getNum(req, "credit");
            double years   = getNum(req, "years");
            double existing = getNum(req, "existingEmi");

            if (income <= 0 || loan <= 0 || months <= 0 || credit < 300 || credit > 900) {
                res.status = 400;
                res.set_content("{\"error\":\"Please enter valid values.\"}", "application/json");
                return;
            }

            Result r = predict(income, loan, months, credit, years, existing);

            std::ostringstream json;
            json << "{\"approved\":" << (r.approved ? "true" : "false")
                 << ",\"probability\":" << std::round(r.probability * 1000) / 10.0
                 << ",\"emi\":" << std::round(r.emi)
                 << ",\"dti\":" << std::round(r.dti * 1000) / 10.0
                 << ",\"reasons\":[";
            for (size_t i = 0; i < r.reasons.size(); i++) {
                if (i) json << ",";
                json << "\"" << escapeJson(r.reasons[i]) << "\"";
            }
            json << "]}";
            res.set_content(json.str(), "application/json");
        } catch (...) {
            res.status = 400;
            res.set_content("{\"error\":\"Invalid input.\"}", "application/json");
        }
    });

    std::cout << "Server running at http://localhost:8080  (Ctrl+C to stop)\n";
    server.listen("0.0.0.0", 8080);
    return 0;
}
