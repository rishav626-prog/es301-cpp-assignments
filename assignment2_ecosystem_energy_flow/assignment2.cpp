#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

struct TrophicLevel {
    std::string name;
    double availableEnergy;
    double transferredToNext;
    double energyLost;
    double percentOfProducer;
};

struct Ecosystem {
    std::string name;
    double producerEnergy;
    std::vector<TrophicLevel> levels;
    double totalPyramidEnergy;
    double totalLost;
};

static double readPositiveDouble(const std::string& prompt) {
    double value = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value > 0.0 && std::isfinite(value)) {
            return value;
        }
        std::cout << "  [Error] Please enter a valid positive number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

static std::string readLineNonEmpty(const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (std::getline(std::cin, line)) {
            // Trim leading/trailing whitespace
            std::size_t first = line.find_first_not_of(" \t\r\n");
            std::size_t last = line.find_last_not_of(" \t\r\n");
            if (first != std::string::npos) {
                return line.substr(first, last - first + 1);
            }
        }
        std::cout << "  [Error] Name cannot be empty.\n";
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

static Ecosystem simulateEcosystem(const std::string& name, double producerEnergy) {
    const std::vector<std::string> levelNames = {
        "Producers",
        "Primary Consumers",
        "Secondary Consumers",
        "Tertiary Consumers"
    };

    Ecosystem eco;
    eco.name = name;
    eco.producerEnergy = producerEnergy;
    eco.totalPyramidEnergy = 0.0;
    eco.totalLost = 0.0;

    double current = producerEnergy;
    for (std::size_t i = 0; i < levelNames.size(); ++i) {
        TrophicLevel level;
        level.name = levelNames[i];
        level.availableEnergy = current;
        level.percentOfProducer = (current / producerEnergy) * 100.0;

        if (i + 1 < levelNames.size()) {
            level.transferredToNext = current * 0.10; // Lindeman's 10% Law
            level.energyLost = current - level.transferredToNext;
            eco.totalLost += level.energyLost;
        } else {
            // Top level: no higher consumer level in this 4-level chain
            level.transferredToNext = 0.0;
            level.energyLost = current; // Eventually dissipated via respiration/decomposition
            eco.totalLost += level.energyLost;
        }

        eco.totalPyramidEnergy += level.availableEnergy;
        eco.levels.push_back(level);
        current *= 0.10;
    }

    return eco;
}

static void printEcosystemTable(const Ecosystem& eco) {
    std::cout << "\n--- Ecosystem: " << eco.name << " ---\n";
    std::cout << std::left << std::setw(21) << "Trophic Level"
              << std::right << std::setw(15) << "Available (J)"
              << std::setw(16) << "Transferred (J)"
              << std::setw(14) << "Lost (J)"
              << std::setw(11) << "% of E0\n";
    std::cout << std::string(77, '-') << "\n";

    std::cout << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < eco.levels.size(); ++i) {
        const auto& lv = eco.levels[i];
        std::cout << std::left << std::setw(21) << lv.name
                  << std::right << std::setw(15) << lv.availableEnergy;
        if (i + 1 < eco.levels.size()) {
            std::cout << std::setw(16) << lv.transferredToNext;
        } else {
            std::cout << std::setw(16) << "N/A (Apex)";
        }
        std::cout << std::setw(14) << lv.energyLost
                  << std::setw(10) << lv.percentOfProducer << "%\n";
    }
    std::cout << std::string(77, '-') << "\n";
    std::cout << "Total Energy Across Trophic Levels (sum): " << eco.totalPyramidEnergy << " J\n";
    std::cout << "Total Energy Lost Across Food Chain     : " << eco.totalLost << " J (100% of E0 eventually dissipated)\n";
    std::cout << "Note: 90% is lost at each transfer (metabolism/heat); apex energy dissipates to decomposers/heat.\n";
}

static void printAsciiPyramid(const Ecosystem& eco) {
    std::cout << "\n  Energy Pyramid (Log10 Visual Scale) - " << eco.name << ":\n";
    // Visual step widths highlight the hierarchical pyramid while showing exact values
    const std::vector<int> widths = {40, 30, 20, 10};
    for (std::size_t i = 0; i < eco.levels.size(); ++i) {
        int w = widths[i];
        int pad = (40 - w) / 2;
        std::cout << "  " << std::string(pad, ' ') << std::string(w, '#')
                  << std::string(pad, ' ') << "  " << std::left << std::setw(20)
                  << eco.levels[i].name << " " << std::fixed << std::setprecision(2)
                  << eco.levels[i].availableEnergy << " J ("
                  << eco.levels[i].percentOfProducer << "%)\n";
    }
}

static void printLinearComparison(const Ecosystem& eco1, const Ecosystem& eco2) {
    std::cout << "\n====================================================================\n";
    std::cout << "          COMPARATIVE ANALYSIS: " << eco1.name << " vs " << eco2.name << "\n";
    std::cout << "====================================================================\n";
    std::cout << std::left << std::setw(21) << "Trophic Level"
              << std::right << std::setw(15) << eco1.name + " (J)"
              << std::setw(15) << eco2.name + " (J)"
              << std::setw(16) << "Difference (J)"
              << std::setw(10) << "Ratio\n";
    std::cout << std::string(77, '-') << "\n";

    std::cout << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < eco1.levels.size(); ++i) {
        double e1 = eco1.levels[i].availableEnergy;
        double e2 = eco2.levels[i].availableEnergy;
        double diff = e1 - e2;
        double ratio = e1 / e2;
        std::cout << std::left << std::setw(21) << eco1.levels[i].name
                  << std::right << std::setw(15) << e1
                  << std::setw(15) << e2
                  << std::setw(16) << diff
                  << std::setw(9) << ratio << "x\n";
    }
    std::cout << std::string(77, '-') << "\n";

    if (eco1.producerEnergy > eco2.producerEnergy) {
        std::cout << "Higher Energy Ecosystem : " << eco1.name << " ("
                  << (eco1.producerEnergy / eco2.producerEnergy) << "x more producer energy than "
                  << eco2.name << ")\n";
    } else if (eco2.producerEnergy > eco1.producerEnergy) {
        std::cout << "Higher Energy Ecosystem : " << eco2.name << " ("
                  << (eco2.producerEnergy / eco1.producerEnergy) << "x more producer energy than "
                  << eco1.name << ")\n";
    } else {
        std::cout << "Both ecosystems have equal initial producer energy.\n";
    }
}

static bool exportSvgChart(const Ecosystem& eco1,
                           const Ecosystem& eco2,
                           const std::string& filename) {
    std::ofstream svg(filename);
    if (!svg.is_open()) {
        return false;
    }

    const int width = 920;
    const int height = 430;
    svg << R"(<?xml version="1.0" encoding="UTF-8"?>)" << '\n';
    svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width
        << "\" height=\"" << height << "\" viewBox=\"0 0 " << width << " " << height << "\">\n";
    svg << "  <rect width=\"100%\" height=\"100%\" fill=\"#ffffff\"/>\n";
    svg << "  <text x=\"460\" y=\"34\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"20\" font-weight=\"bold\" fill=\"#1e293b\">"
           "Ecosystem Energy Flow Comparison (10% Transfer Law)</text>\n";
    svg << "  <text x=\"460\" y=\"56\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"13\" fill=\"#475569\">" << escapeXml(eco1.name) << " (E0 = "
        << formatFixed(eco1.producerEnergy) << " J)  vs  " << escapeXml(eco2.name) << " (E0 = "
        << formatFixed(eco2.producerEnergy) << " J)  |  Log10 Scale Bar Chart</text>\n";

    // Left: Grouped bar chart on log10 scale
    const double left = 80.0;
    const double top = 95.0;
    const double plotW = 470.0;
    const double plotH = 240.0;
    const double baseY = top + plotH;

    double maxE = std::max(eco1.producerEnergy, eco2.producerEnergy);
    double minE = std::min(eco1.levels.back().availableEnergy, eco2.levels.back().availableEnergy);
    double logMax = std::ceil(std::log10(maxE));
    double logMin = std::floor(std::log10(std::max(minE, 0.001)));
    if (logMax <= logMin) logMax = logMin + 1.0;

    int steps = static_cast<int>(logMax - logMin);
    for (int i = 0; i <= steps; ++i) {
        double p = logMin + i;
        double y = baseY - (static_cast<double>(i) / steps) * plotH;
        svg << "  <line x1=\"" << left << "\" y1=\"" << y << "\" x2=\"" << (left + plotW)
            << "\" y2=\"" << y << "\" stroke=\"#e2e8f0\" stroke-width=\"1\"/>\n";
        svg << "  <text x=\"" << (left - 8) << "\" y=\"" << (y + 4)
            << "\" text-anchor=\"end\" font-family=\"Arial, sans-serif\" font-size=\"11\" fill=\"#64748b\">"
            << "10^" << static_cast<int>(p) << "</text>\n";
    }

    svg << "  <line x1=\"" << left << "\" y1=\"" << top << "\" x2=\"" << left
        << "\" y2=\"" << baseY << "\" stroke=\"#334155\" stroke-width=\"1.5\"/>\n";
    svg << "  <line x1=\"" << left << "\" y1=\"" << baseY << "\" x2=\"" << (left + plotW)
        << "\" y2=\"" << baseY << "\" stroke=\"#334155\" stroke-width=\"1.5\"/>\n";

    double groupW = plotW / 4.0;
    double barW = groupW * 0.30;
    const std::vector<std::string> shortLabels = {"Producers", "Primary", "Secondary", "Tertiary"};

    for (std::size_t i = 0; i < 4; ++i) {
        double e1 = std::max(eco1.levels[i].availableEnergy, 0.001);
        double e2 = std::max(eco2.levels[i].availableEnergy, 0.001);
        double h1 = ((std::log10(e1) - logMin) / (logMax - logMin)) * plotH;
        double h2 = ((std::log10(e2) - logMin) / (logMax - logMin)) * plotH;
        h1 = std::clamp(h1, 2.0, plotH);
        h2 = std::clamp(h2, 2.0, plotH);

        double gx = left + i * groupW + groupW * 0.16;
        svg << "  <rect x=\"" << gx << "\" y=\"" << (baseY - h1) << "\" width=\"" << barW
            << "\" height=\"" << h1 << "\" rx=\"2\" fill=\"#15803d\"/>\n";
        svg << "  <rect x=\"" << (gx + barW + 6) << "\" y=\"" << (baseY - h2) << "\" width=\"" << barW
            << "\" height=\"" << h2 << "\" rx=\"2\" fill=\"#d97706\"/>\n";

        svg << "  <text x=\"" << (gx + barW / 2.0) << "\" y=\"" << (baseY - h1 - 5)
            << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"9\" fill=\"#14532d\">"
            << formatFixed(eco1.levels[i].availableEnergy, 0) << "</text>\n";
        svg << "  <text x=\"" << (gx + barW + 6 + barW / 2.0) << "\" y=\"" << (baseY - h2 - 5)
            << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"9\" fill=\"#92400e\">"
            << formatFixed(eco2.levels[i].availableEnergy, 0) << "</text>\n";

        svg << "  <text x=\"" << (gx + barW + 3) << "\" y=\"" << (baseY + 20)
            << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"12\" fill=\"#334155\">"
            << shortLabels[i] << "</text>\n";
    }

    // Legend below bar chart
    svg << "  <rect x=\"185\" y=\"374\" width=\"14\" height=\"14\" rx=\"2\" fill=\"#15803d\"/>\n";
    svg << "  <text x=\"205\" y=\"386\" font-family=\"Arial, sans-serif\" font-size=\"12\" fill=\"#334155\">"
        << escapeXml(eco1.name) << "</text>\n";
    svg << "  <rect x=\"335\" y=\"374\" width=\"14\" height=\"14\" rx=\"2\" fill=\"#d97706\"/>\n";
    svg << "  <text x=\"355\" y=\"386\" font-family=\"Arial, sans-serif\" font-size=\"12\" fill=\"#334155\">"
        << escapeXml(eco2.name) << "</text>\n";

    // Right: Conceptual Ecological Pyramid (10% Rule)
    const double px = 735.0;
    svg << "  <text x=\"" << px << "\" y=\"84\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"14\" font-weight=\"bold\" fill=\"#334155\">Trophic Energy Pyramid</text>\n";
    const std::vector<std::string> pyrColors = {"#16a34a", "#65a30d", "#eab308", "#ef4444"};
    const std::vector<std::string> pyrText = {
        "Producers (100%)",
        "Primary (10%)",
        "Secondary (1%)",
        "Tertiary (0.1%)"
    };
    const std::vector<double> halfW = {130.0, 95.0, 62.0, 34.0};
    for (int i = 0; i < 4; ++i) {
        double yBottom = 325.0 - i * 58.0;
        double yTop = yBottom - 50.0;
        double topHalf = (i < 3) ? halfW[i + 1] : 18.0;
        double botHalf = halfW[i];
        svg << "  <polygon points=\""
            << (px - botHalf) << "," << yBottom << " "
            << (px + botHalf) << "," << yBottom << " "
            << (px + topHalf) << "," << yTop << " "
            << (px - topHalf) << "," << yTop
            << "\" fill=\"" << pyrColors[i] << "\" stroke=\"#ffffff\" stroke-width=\"2\"/>\n";
        svg << "  <text x=\"" << px << "\" y=\"" << (yBottom - 20)
            << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"11\" "
               "font-weight=\"bold\" fill=\"#ffffff\">" << pyrText[i] << "</text>\n";
    }
    svg << "  <text x=\"" << px << "\" y=\"352\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"11\" fill=\"#64748b\">90% lost as heat/metabolism per step</text>\n";

    svg << "  <text x=\"460\" y=\"414\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"10\" fill=\"#94a3b8\">ES-301 Assignment 2 - Generated by C++</text>\n";
    svg << "</svg>\n";
    return true;
}

int main() {
    std::cout << "====================================================================\n";
    std::cout << "  ES-301 Assignment 2: Ecosystem Analysis - Food Chain & Energy Flow\n";
    std::cout << "====================================================================\n\n";

    std::cout << "Enter details for two ecosystems to simulate and compare:\n\n";
    std::string name1 = readLineNonEmpty("Ecosystem 1 Name (e.g., Forest)    : ");
    double energy1 = readPositiveDouble("Initial Producer Energy E0 (Joules): ");
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "\n";
    std::string name2 = readLineNonEmpty("Ecosystem 2 Name (e.g., Grassland) : ");
    double energy2 = readPositiveDouble("Initial Producer Energy E0 (Joules): ");

    Ecosystem eco1 = simulateEcosystem(name1, energy1);
    Ecosystem eco2 = simulateEcosystem(name2, energy2);

    std::cout << "\n====================================================================\n";
    std::cout << "                   ENERGY DISTRIBUTION TABLES\n";
    std::cout << "====================================================================";
    printEcosystemTable(eco1);
    printEcosystemTable(eco2);

    std::cout << "\n====================================================================\n";
    std::cout << "                GRAPHICAL REPRESENTATION (ASCII)\n";
    std::cout << "====================================================================";
    printAsciiPyramid(eco1);
    printAsciiPyramid(eco2);

    printLinearComparison(eco1, eco2);

    const std::string svgFile = "assignment2_energy_flow.svg";
    if (exportSvgChart(eco1, eco2, svgFile)) {
        std::cout << "\n[Chart Saved] Energy flow chart exported to: " << svgFile << "\n";
    } else {
        std::cout << "\n[Warning] Could not write SVG chart file: " << svgFile << "\n";
    }

    return 0;
}
