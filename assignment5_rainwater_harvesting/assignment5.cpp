#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>

static double readPositiveDouble(const std::string& prompt) {
    double val = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val > 0.0 && std::isfinite(val)) {
            return val;
        }
        std::cout << "  [Error] Please enter a valid positive number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

static double readDoubleInRange(const std::string& prompt, double minVal, double maxVal) {
    double val = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= minVal && val <= maxVal && std::isfinite(val)) {
            return val;
        }
        std::cout << "  [Error] Please enter a value between " << minVal << " and " << maxVal << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

static long long readPositiveInt(const std::string& prompt) {
    long long val = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val > 0) {
            return val;
        }
        std::cout << "  [Error] Please enter a positive whole number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

static std::string formatFixed(double value, int precision = 2) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision) << value;
    return oss.str();
}

static bool exportSvgChart(double harvestedM3,
                           double demandM3,
                           double fulfilledPct,
                           double area,
                           double rainfall,
                           double efficiency,
                           const std::string& filename) {
    std::ofstream svg(filename);
    if (!svg.is_open()) return false;

    const int width = 880;
    const int height = 400;
    svg << R"(<?xml version="1.0" encoding="UTF-8"?>)" << '\n';
    svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width
        << "\" height=\"" << height << "\" viewBox=\"0 0 " << width << " " << height << "\">\n";
    svg << "  <rect width=\"100%\" height=\"100%\" fill=\"#ffffff\"/>\n";
    svg << "  <text x=\"440\" y=\"34\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"20\" font-weight=\"bold\" fill=\"#1e293b\">"
           "Rainwater Harvesting vs Annual Water Demand</text>\n";
    svg << "  <text x=\"440\" y=\"56\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"13\" fill=\"#475569\">Roof Area: " << formatFixed(area, 1)
        << " m&#178;  |  Rainfall: " << formatFixed(rainfall, 1)
        << " mm  |  Efficiency: " << formatFixed(efficiency, 2)
        << "  |  Demand Coverage: " << formatFixed(fulfilledPct, 1) << "%</text>\n";

    // Left panel: Volume comparison bar chart
    const double left = 80.0;
    const double top = 95.0;
    const double plotW = 390.0;
    const double plotH = 215.0;
    const double baseY = top + plotH;

    double maxVal = std::max({harvestedM3, demandM3, 1.0});
    double yMax = std::ceil(maxVal * 1.15);

    for (int i = 0; i <= 4; ++i) {
        double v = yMax * (i / 4.0);
        double y = baseY - (i / 4.0) * plotH;
        svg << "  <line x1=\"" << left << "\" y1=\"" << y << "\" x2=\"" << (left + plotW)
            << "\" y2=\"" << y << "\" stroke=\"#e2e8f0\" stroke-width=\"1\"/>\n";
        svg << "  <text x=\"" << (left - 8) << "\" y=\"" << (y + 4)
            << "\" text-anchor=\"end\" font-family=\"Arial, sans-serif\" font-size=\"11\" fill=\"#64748b\">"
            << formatFixed(v, 0) << " m&#179;</text>\n";
    }

    svg << "  <line x1=\"" << left << "\" y1=\"" << top << "\" x2=\"" << left
        << "\" y2=\"" << baseY << "\" stroke=\"#334155\" stroke-width=\"1.5\"/>\n";
    svg << "  <line x1=\"" << left << "\" y1=\"" << baseY << "\" x2=\"" << (left + plotW)
        << "\" y2=\"" << baseY << "\" stroke=\"#334155\" stroke-width=\"1.5\"/>\n";

    double hHarv = (harvestedM3 / yMax) * plotH;
    double hDem = (demandM3 / yMax) * plotH;
    double barW = 95.0;
    double x1 = left + 65.0;
    double x2 = left + 230.0;

    svg << "  <rect x=\"" << x1 << "\" y=\"" << (baseY - hHarv) << "\" width=\"" << barW
        << "\" height=\"" << hHarv << "\" rx=\"4\" fill=\"#0ea5e9\"/>\n";
    svg << "  <text x=\"" << (x1 + barW / 2.0) << "\" y=\"" << (baseY - hHarv - 8)
        << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"12\" "
           "font-weight=\"bold\" fill=\"#0369a1\">" << formatFixed(harvestedM3, 2) << " m&#179;</text>\n";
    svg << "  <text x=\"" << (x1 + barW / 2.0) << "\" y=\"" << (baseY + 22)
        << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"12\" fill=\"#334155\">"
           "Rainwater Harvested</text>\n";

    svg << "  <rect x=\"" << x2 << "\" y=\"" << (baseY - hDem) << "\" width=\"" << barW
        << "\" height=\"" << hDem << "\" rx=\"4\" fill=\"#6366f1\"/>\n";
    svg << "  <text x=\"" << (x2 + barW / 2.0) << "\" y=\"" << (baseY - hDem - 8)
        << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"12\" "
           "font-weight=\"bold\" fill=\"#4338ca\">" << formatFixed(demandM3, 2) << " m&#179;</text>\n";
    svg << "  <text x=\"" << (x2 + barW / 2.0) << "\" y=\"" << (baseY + 22)
        << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"12\" fill=\"#334155\">"
           "Annual Demand</text>\n";

    // Right panel: Demand Coverage Progress Ring
    const double cx = 675.0;
    const double cy = 205.0;
    const double r = 82.0;
    const double circumference = 2.0 * 3.14159265358979323846 * r;
    double cappedPct = std::clamp(fulfilledPct, 0.0, 100.0);
    double dashLen = (cappedPct / 100.0) * circumference;

    svg << "  <text x=\"" << cx << "\" y=\"88\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"14\" font-weight=\"bold\" fill=\"#334155\">Annual Demand Fulfilled</text>\n";
    svg << "  <circle cx=\"" << cx << "\" cy=\"" << cy << "\" r=\"" << r
        << "\" fill=\"none\" stroke=\"#e2e8f0\" stroke-width=\"20\"/>\n";
    svg << "  <circle cx=\"" << cx << "\" cy=\"" << cy << "\" r=\"" << r
        << "\" fill=\"none\" stroke=\"" << (fulfilledPct >= 100.0 ? "#16a34a" : "#0ea5e9")
        << "\" stroke-width=\"20\" stroke-dasharray=\"" << dashLen << " " << circumference
        << "\" transform=\"rotate(-90 " << cx << " " << cy << ")\"/>\n";
    svg << "  <text x=\"" << cx << "\" y=\"" << (cy + 8)
        << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"28\" "
           "font-weight=\"bold\" fill=\"#0f172a\">" << formatFixed(fulfilledPct, 1) << "%</text>\n";
    svg << "  <text x=\"" << cx << "\" y=\"" << (cy + 28)
        << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"11\" fill=\"#64748b\">"
        << (fulfilledPct >= 100.0 ? "Full coverage + surplus" : "of yearly demand") << "</text>\n";

    svg << "  <text x=\"440\" y=\"380\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"10\" fill=\"#94a3b8\">ES-301 Assignment 5 - Generated by C++</text>\n";
    svg << "</svg>\n";
    return true;
}

int main() {
    std::cout << "====================================================================\n";
    std::cout << "  ES-301 Assignment 5: Rainwater Harvesting & Conservation Calc\n";
    std::cout << "====================================================================\n\n";

    std::cout << "Typical Collection Efficiencies (C):\n";
    std::cout << "  Concrete/RCC roof: 0.80 - 0.90 | Tiled/Metal roof: 0.75 - 0.85\n\n";

    double area = readPositiveDouble("  Rooftop area A (in square metres, m^2)          : ");
    double rainfall = readPositiveDouble("  Annual rainfall R (in millimetres, mm)          : ");
    double efficiency = readDoubleInRange("  Collection efficiency C (decimal, 0.01 - 1.00)  : ", 0.01, 1.0);
    long long people = readPositiveInt("  Number of people (residents/campus users)       : ");
    double dailyPerPersonL = readPositiveDouble("  Daily water consumption per person (litres/day) : ");

    // Formula from assignment: V = A * R * C / 1000  (in m^3)
    double harvestedM3 = (area * rainfall * efficiency) / 1000.0;
    double harvestedLitres = harvestedM3 * 1000.0;

    // Annual water demand (365 days)
    double annualDemandLitres = static_cast<double>(people) * dailyPerPersonL * 365.0;
    double annualDemandM3 = annualDemandLitres / 1000.0;

    double fulfilledPct = (harvestedM3 / annualDemandM3) * 100.0;
    double balanceM3 = harvestedM3 - annualDemandM3;
    double daysSupply = harvestedLitres / (static_cast<double>(people) * dailyPerPersonL);

    std::cout << "\n====================================================================\n";
    std::cout << "          RAINWATER HARVESTING & WATER-SAVING ANALYSIS\n";
    std::cout << "====================================================================\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Formula Applied            : V = A * R * C / 1000\n";
    std::cout << "  Inputs                     : A = " << area << " m^2, R = " << rainfall
              << " mm, C = " << efficiency << "\n";
    std::cout << std::string(68, '-') << "\n";
    std::cout << "  Potential Rainwater Harvest: " << harvestedM3 << " m^3/year ("
              << harvestedLitres << " litres/year)\n";
    std::cout << "  Annual Water Demand        : " << annualDemandM3 << " m^3/year ("
              << annualDemandLitres << " litres/year)\n";
    std::cout << "  Demand Fulfilled           : " << fulfilledPct << "%\n";
    std::cout << "  Equivalent Days of Supply  : " << daysSupply << " days/year\n";

    if (balanceM3 >= 0.0) {
        std::cout << "  Net Annual Balance         : SURPLUS of " << balanceM3
                  << " m^3 (" << (balanceM3 * 1000.0) << " litres)\n";
    } else {
        std::cout << "  Net Annual Balance         : DEFICIT of " << (-balanceM3)
                  << " m^3 (" << (-balanceM3 * 1000.0) << " litres)\n";
    }

    // ASCII comparison chart
    std::cout << "\n--- Visual Comparison: Harvested vs Annual Demand ---\n";
    double maxVol = std::max(harvestedM3, annualDemandM3);
    const int maxBar = 40;
    int harvLen = std::max(1, static_cast<int>(std::round((harvestedM3 / maxVol) * maxBar)));
    int demLen = std::max(1, static_cast<int>(std::round((annualDemandM3 / maxVol) * maxBar)));
    std::cout << "  Harvested : ";
    for (int i = 0; i < harvLen; ++i) std::cout << '#';
    std::cout << " " << harvestedM3 << " m^3\n";
    std::cout << "  Demand    : ";
    for (int i = 0; i < demLen; ++i) std::cout << '=';
    std::cout << " " << annualDemandM3 << " m^3\n";

    // Tailored Water Conservation Measures
    std::cout << "\n====================================================================\n";
    std::cout << "                 SUGGESTED WATER CONSERVATION MEASURES\n";
    std::cout << "====================================================================\n";
    if (fulfilledPct >= 100.0) {
        std::cout << "  Status: Self-Sufficient Potential (Harvest >= 100% of annual demand)\n";
        std::cout << "  - Construct high-capacity storage tanks plus groundwater recharge pits for surplus.\n";
        std::cout << "  - Install first-flush diverters and sand/charcoal filters for potable use.\n";
    } else if (fulfilledPct >= 50.0) {
        std::cout << "  Status: High Potential (" << fulfilledPct << "% of demand covered)\n";
        std::cout << "  - Size cisterns to bridge dry-season months and maximize monsoon capture.\n";
        std::cout << "  - Pair harvested water with low-flow aerators/dual-flush toilets to push coverage higher.\n";
    } else {
        std::cout << "  Status: Supplementary Potential (" << fulfilledPct << "% of demand covered)\n";
        std::cout << "  - Combine rainwater harvesting with greywater recycling for gardening and flushing.\n";
        std::cout << "  - Expand catchment area (terraces, parking sheds) and maintain clean gutters.\n";
    }
    std::cout << "  - Fix leaking taps and pipes promptly; a single dripping tap wastes >15 L/day.\n";
    std::cout << "  - Use drip irrigation and native drought-tolerant plants in landscaping.\n";
    std::cout << "  - Install water meters and promote conservation awareness among all occupants.\n";

    const std::string svgFile = "assignment5_rainwater.svg";
    if (exportSvgChart(harvestedM3, annualDemandM3, fulfilledPct, area, rainfall, efficiency, svgFile)) {
        std::cout << "\n[Chart Saved] Water balance chart exported to: " << svgFile << "\n";
    } else {
        std::cout << "\n[Warning] Could not write SVG chart file: " << svgFile << "\n";
    }

    return 0;
}
