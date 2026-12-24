#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

struct EnergySource {
    std::string name;
    bool isRenewable;
    double energyKWh;
    double percentage;
    std::string color;
};

static double readNonNegativeDouble(const std::string& prompt) {
    double value = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= 0.0 && std::isfinite(value)) {
            return value;
        }
        std::cout << "  [Error] Please enter a valid non-negative number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

static std::string escapeXml(const std::string& text) {
    std::string out;
    out.reserve(text.size());
    for (char c : text) {
        switch (c) {
            case '&': out += "&amp;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '"': out += "&quot;"; break;
            default: out += c; break;
        }
    }
    return out;
}

static std::string formatFixed(double value, int precision = 2) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision) << value;
    return oss.str();
}

static void printAsciiBarChart(const std::vector<EnergySource>& sources) {
    const int maxBarWidth = 40;
    std::cout << "\n--- Graphical Comparison: Percentage Contribution (Bar Graph) ---\n\n";
    double maxPct = 0.0;
    for (const auto& s : sources) {
        maxPct = std::max(maxPct, s.percentage);
    }

    for (const auto& s : sources) {
        int barLen = (maxPct > 0.0)
                         ? static_cast<int>(std::round((s.percentage / maxPct) * maxBarWidth))
                         : 0;
        std::cout << std::left << std::setw(11) << s.name << " | ";
        for (int i = 0; i < barLen; ++i) {
            std::cout << '#';
        }
        std::cout << " " << std::fixed << std::setprecision(2) << s.percentage << "% ("
                  << s.energyKWh << " kWh)\n";
    }
    std::cout << std::string(11, ' ') << " +" << std::string(maxBarWidth + 2, '-') << ">\n";
    std::cout << std::string(13, ' ') << "0% (scaled relative to max contributor: "
              << std::fixed << std::setprecision(2) << maxPct << "%)\n";
}

static void printRenewableSplitBar(double renewablePct, double nonRenewablePct) {
    const int width = 40;
    int renewLen = static_cast<int>(std::round((renewablePct / 100.0) * width));
    renewLen = std::clamp(renewLen, 0, width);
    int nonRenewLen = width - renewLen;

    std::cout << "\n--- Renewable vs Non-Renewable Share ---\n";
    std::cout << "[";
    for (int i = 0; i < renewLen; ++i) std::cout << 'R';
    for (int i = 0; i < nonRenewLen; ++i) std::cout << 'N';
    std::cout << "]\n";
    std::cout << "  R = Renewable     : " << std::fixed << std::setprecision(2) << renewablePct << "%\n";
    std::cout << "  N = Non-Renewable : " << std::fixed << std::setprecision(2) << nonRenewablePct << "%\n";
}

static bool exportSvgChart(const std::vector<EnergySource>& sources,
                           double totalEnergy,
                           double renewableTotal,
                           double nonRenewableTotal,
                           const std::string& filename) {
    std::ofstream svg(filename);
    if (!svg.is_open()) {
        return false;
    }

    const int width = 900;
    const int height = 430;
    svg << R"(<?xml version="1.0" encoding="UTF-8"?>)" << '\n';
    svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width
        << "\" height=\"" << height << "\" viewBox=\"0 0 " << width << " " << height << "\">\n";
    svg << "  <rect width=\"100%\" height=\"100%\" fill=\"#ffffff\"/>\n";
    svg << "  <text x=\"450\" y=\"34\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"20\" font-weight=\"bold\" fill=\"#1e293b\">"
           "Renewable Energy Consumption &amp; Contribution Analysis</text>\n";
    svg << "  <text x=\"450\" y=\"56\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"13\" fill=\"#475569\">Total Energy: " << formatFixed(totalEnergy)
        << " kWh  |  Renewable: " << formatFixed(renewableTotal)
        << " kWh  |  Non-Renewable: " << formatFixed(nonRenewableTotal) << " kWh</text>\n";

    // Left panel: Bar chart
    const double chartLeft = 65.0;
    const double chartTop = 95.0;
    const double chartWidth = 420.0;
    const double chartHeight = 240.0;
    const double baseY = chartTop + chartHeight;

    svg << "  <text x=\"275\" y=\"84\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"14\" font-weight=\"bold\" fill=\"#334155\">Bar Chart (% Contribution)</text>\n";

    double maxPct = 0.0;
    for (const auto& s : sources) {
        maxPct = std::max(maxPct, s.percentage);
    }
    double yAxisMax = std::max(10.0, std::ceil(maxPct / 10.0) * 10.0);

    // Grid lines
    for (int i = 0; i <= 5; ++i) {
        double pctVal = yAxisMax * (i / 5.0);
        double y = baseY - (i / 5.0) * chartHeight;
        svg << "  <line x1=\"" << chartLeft << "\" y1=\"" << y << "\" x2=\""
            << (chartLeft + chartWidth) << "\" y2=\"" << y
            << "\" stroke=\"#e2e8f0\" stroke-width=\"1\"/>\n";
        svg << "  <text x=\"" << (chartLeft - 8) << "\" y=\"" << (y + 4)
            << "\" text-anchor=\"end\" font-family=\"Arial, sans-serif\" font-size=\"11\" fill=\"#64748b\">"
            << formatFixed(pctVal, 0) << "%</text>\n";
    }

    // Axes
    svg << "  <line x1=\"" << chartLeft << "\" y1=\"" << chartTop << "\" x2=\""
        << chartLeft << "\" y2=\"" << baseY << "\" stroke=\"#334155\" stroke-width=\"1.5\"/>\n";
    svg << "  <line x1=\"" << chartLeft << "\" y1=\"" << baseY << "\" x2=\""
        << (chartLeft + chartWidth) << "\" y2=\"" << baseY << "\" stroke=\"#334155\" stroke-width=\"1.5\"/>\n";

    double slotW = chartWidth / static_cast<double>(sources.size());
    double barW = slotW * 0.58;
    for (std::size_t i = 0; i < sources.size(); ++i) {
        const auto& s = sources[i];
        double barH = (yAxisMax > 0.0) ? (s.percentage / yAxisMax) * chartHeight : 0.0;
        double x = chartLeft + i * slotW + (slotW - barW) / 2.0;
        double y = baseY - barH;
        svg << "  <rect x=\"" << x << "\" y=\"" << y << "\" width=\"" << barW
            << "\" height=\"" << barH << "\" rx=\"3\" fill=\"" << s.color << "\"/>\n";
        svg << "  <text x=\"" << (x + barW / 2.0) << "\" y=\"" << (y - 6)
            << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"11\" "
               "font-weight=\"bold\" fill=\"#1e293b\">" << formatFixed(s.percentage, 1) << "%</text>\n";
        svg << "  <text x=\"" << (x + barW / 2.0) << "\" y=\"" << (baseY + 18)
            << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"12\" fill=\"#334155\">"
            << escapeXml(s.name) << "</text>\n";
        svg << "  <text x=\"" << (x + barW / 2.0) << "\" y=\"" << (baseY + 34)
            << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"10\" fill=\"#64748b\">"
            << (s.isRenewable ? "(Renew.)" : "(Non-Ren.)") << "</text>\n";
    }

    // Right panel: Pie chart
    const double cx = 695.0;
    const double cy = 215.0;
    const double radius = 105.0;
    const double pi = 3.14159265358979323846;

    svg << "  <text x=\"" << cx << "\" y=\"84\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"14\" font-weight=\"bold\" fill=\"#334155\">Pie Chart (Share of Total)</text>\n";

    if (totalEnergy > 0.0) {
        double startAngle = -pi / 2.0;
        for (const auto& s : sources) {
            if (s.energyKWh <= 0.0) continue;
            double sliceAngle = (s.energyKWh / totalEnergy) * 2.0 * pi;
            double endAngle = startAngle + sliceAngle;
            if (sliceAngle >= 2.0 * pi - 1e-6) {
                svg << "  <circle cx=\"" << cx << "\" cy=\"" << cy << "\" r=\"" << radius
                    << "\" fill=\"" << s.color << "\" stroke=\"#ffffff\" stroke-width=\"1.5\"/>\n";
            } else {
                double x1 = cx + radius * std::cos(startAngle);
                double y1 = cy + radius * std::sin(startAngle);
                double x2 = cx + radius * std::cos(endAngle);
                double y2 = cy + radius * std::sin(endAngle);
                int largeArc = (sliceAngle > pi) ? 1 : 0;
                svg << "  <path d=\"M " << cx << " " << cy << " L " << x1 << " " << y1
                    << " A " << radius << " " << radius << " 0 " << largeArc << " 1 "
                    << x2 << " " << y2 << " Z\" fill=\"" << s.color
                    << "\" stroke=\"#ffffff\" stroke-width=\"1.5\"/>\n";
            }
            startAngle = endAngle;
        }
    } else {
        svg << "  <circle cx=\"" << cx << "\" cy=\"" << cy << "\" r=\"" << radius
            << "\" fill=\"#e2e8f0\"/>\n";
    }

    // Legend
    double legendY = 348.0;
    double legendX = 530.0;
    for (std::size_t i = 0; i < sources.size(); ++i) {
        double x = legendX + (i % 3) * 120.0;
        double y = legendY + (i / 3) * 24.0;
        svg << "  <rect x=\"" << x << "\" y=\"" << y << "\" width=\"12\" height=\"12\" rx=\"2\" fill=\""
            << sources[i].color << "\"/>\n";
        svg << "  <text x=\"" << (x + 17) << "\" y=\"" << (y + 10)
            << "\" font-family=\"Arial, sans-serif\" font-size=\"11\" fill=\"#334155\">"
            << escapeXml(sources[i].name) << " (" << formatFixed(sources[i].percentage, 1) << "%)</text>\n";
    }

    svg << "  <text x=\"450\" y=\"412\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"10\" fill=\"#94a3b8\">ES-301 Assignment 1 - Generated by C++</text>\n";
    svg << "</svg>\n";
    return true;
}

int main() {
    std::vector<EnergySource> sources = {
        {"Coal",      false, 0.0, 0.0, "#475569"},
        {"Petroleum", false, 0.0, 0.0, "#94a3b8"},
        {"Solar",     true,  0.0, 0.0, "#f59e0b"},
        {"Wind",      true,  0.0, 0.0, "#0ea5e9"},
        {"Biomass",   true,  0.0, 0.0, "#22c55e"}
    };

    std::cout << "====================================================================\n";
    std::cout << "  ES-301 Assignment 1: Renewable Energy Consumption & Efficiency\n";
    std::cout << "====================================================================\n\n";
    std::cout << "Enter energy generated (in kWh) for each of the five sources:\n";

    double totalEnergy = 0.0;
    for (auto& s : sources) {
        s.energyKWh = readNonNegativeDouble("  " + s.name + " (kWh): ");
        totalEnergy += s.energyKWh;
    }

    double renewableTotal = 0.0;
    double nonRenewableTotal = 0.0;
    for (auto& s : sources) {
        s.percentage = (totalEnergy > 0.0) ? (s.energyKWh / totalEnergy) * 100.0 : 0.0;
        if (s.isRenewable) {
            renewableTotal += s.energyKWh;
        } else {
            nonRenewableTotal += s.energyKWh;
        }
    }

    double maxEnergy = sources.front().energyKWh;
    for (const auto& s : sources) {
        maxEnergy = std::max(maxEnergy, s.energyKWh);
    }

    std::cout << "\n====================================================================\n";
    std::cout << "                    ENERGY CONSUMPTION SUMMARY\n";
    std::cout << "====================================================================\n";
    std::cout << std::left << std::setw(13) << "Source"
              << std::setw(16) << "Category"
              << std::right << std::setw(16) << "Energy (kWh)"
              << std::setw(20) << "Contribution (%)\n";
    std::cout << std::string(66, '-') << "\n";

    std::cout << std::fixed << std::setprecision(2);
    for (const auto& s : sources) {
        std::cout << std::left << std::setw(13) << s.name
                  << std::setw(16) << (s.isRenewable ? "Renewable" : "Non-Renewable")
                  << std::right << std::setw(16) << s.energyKWh
                  << std::setw(18) << s.percentage << "%\n";
    }
    std::cout << std::string(66, '-') << "\n";
    std::cout << std::left << std::setw(29) << "TOTAL"
              << std::right << std::setw(16) << totalEnergy
              << std::setw(18) << (totalEnergy > 0.0 ? 100.00 : 0.00) << "%\n";

    double renewablePct = (totalEnergy > 0.0) ? (renewableTotal / totalEnergy) * 100.0 : 0.0;
    double nonRenewablePct = (totalEnergy > 0.0) ? (nonRenewableTotal / totalEnergy) * 100.0 : 0.0;

    std::cout << "\n--- Category Totals & Sustainability Summary ---\n";
    std::cout << "  Total Renewable Energy     : " << renewableTotal << " kWh ("
              << renewablePct << "%)\n";
    std::cout << "  Total Non-Renewable Energy : " << nonRenewableTotal << " kWh ("
              << nonRenewablePct << "%)\n";

    std::cout << "  Maximum Contributor(s)     : ";
    if (totalEnergy == 0.0) {
        std::cout << "None (all inputs are 0 kWh)\n";
    } else {
        bool first = true;
        for (const auto& s : sources) {
            if (std::fabs(s.energyKWh - maxEnergy) < 1e-9) {
                if (!first) std::cout << ", ";
                std::cout << s.name << " (" << s.energyKWh << " kWh, " << s.percentage << "%)";
                first = false;
            }
        }
        std::cout << "\n";
    }

    // Sustainability assessment
    std::cout << "  Sustainability Rating      : ";
    if (totalEnergy == 0.0) {
        std::cout << "N/A (no energy data recorded)\n";
    } else if (renewablePct >= 70.0) {
        std::cout << "High (Strong sustainable energy mix)\n";
    } else if (renewablePct >= 40.0) {
        std::cout << "Moderate (Transitioning toward renewables)\n";
    } else {
        std::cout << "Low (Heavy reliance on fossil fuels)\n";
    }

    printAsciiBarChart(sources);
    printRenewableSplitBar(renewablePct, nonRenewablePct);

    const std::string svgFile = "assignment1_chart.svg";
    if (exportSvgChart(sources, totalEnergy, renewableTotal, nonRenewableTotal, svgFile)) {
        std::cout << "\n[Chart Saved] Bar & Pie chart exported to: " << svgFile << "\n";
    } else {
        std::cout << "\n[Warning] Could not write SVG chart file: " << svgFile << "\n";
    }

    return 0;
}
