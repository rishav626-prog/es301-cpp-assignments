#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

struct Species {
    std::string name;
    std::string type;     // "Plant" or "Animal"
    std::string category; // "Common", "Endangered", or "Endemic"
    long long population;
};

static std::string toLowerCopy(const std::string& s) {
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return out;
}

static std::string trim(const std::string& s) {
    std::size_t first = s.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    std::size_t last = s.find_last_not_of(" \t\r\n");
    return s.substr(first, last - first + 1);
}

static int readIntInRange(const std::string& prompt, int minVal, int maxVal) {
    int val = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= minVal && val <= maxVal) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cout << "  [Error] Enter an integer between " << minVal << " and " << maxVal << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

static long long readPositiveLongLong(const std::string& prompt) {
    long long val = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val > 0) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return val;
        }
        std::cout << "  [Error] Enter a positive integer population count.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

static std::string readNonEmptyLine(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (std::getline(std::cin, line)) {
            line = trim(line);
            if (!line.empty()) return line;
        }
        std::cout << "  [Error] Input cannot be empty.\n";
    }
}

static std::string readType() {
    while (true) {
        std::string input = toLowerCopy(readNonEmptyLine("    Type (Plant/Animal): "));
        if (input == "plant" || input == "p") return "Plant";
        if (input == "animal" || input == "a") return "Animal";
        std::cout << "  [Error] Please enter 'Plant' or 'Animal'.\n";
    }
}

static std::string readCategory() {
    while (true) {
        std::string input = toLowerCopy(
            readNonEmptyLine("    Category (Common/Endangered/Endemic): "));
        if (input == "common" || input == "c") return "Common";
        if (input == "endangered" || input == "en") return "Endangered";
        if (input == "endemic" || input == "ed") return "Endemic";
        std::cout << "  [Error] Please enter 'Common', 'Endangered', or 'Endemic'.\n";
    }
}

static std::vector<Species> loadDefaultDataset() {
    return {
        {"Neem Tree",           "Plant",  "Common",     450},
        {"Banyan Tree",         "Plant",  "Common",     120},
        {"Malabar Gliding Frog","Animal", "Endemic",     38},
        {"Bengal Tiger",        "Animal", "Endangered",  14},
        {"Indian Giant Squirrel","Animal","Endemic",     62},
        {"Rauvolfia Serpentina","Plant",  "Endangered",  27},
        {"Spotted Deer",        "Animal", "Common",     310},
        {"Nilgiri Tahr",        "Animal", "Endangered",  19},
        {"Teak Tree",           "Plant",  "Common",     280},
        {"Malabar Lily",        "Plant",  "Endemic",     45}
    };
}

static void addCustomSpecies(std::vector<Species>& dataset) {
    int count = readIntInRange("How many species do you want to add? (1-50): ", 1, 50);
    for (int i = 0; i < count; ++i) {
        std::cout << "\n  Species #" << (i + 1) << ":\n";
        Species sp;
        sp.name = readNonEmptyLine("    Name: ");
        sp.type = readType();
        sp.category = readCategory();
        sp.population = readPositiveLongLong("    Population count: ");
        dataset.push_back(sp);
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

static std::string categoryColor(const std::string& cat) {
    if (cat == "Endangered") return "#dc2626";
    if (cat == "Endemic") return "#d97706";
    return "#16a34a";
}

static bool exportCsv(const std::vector<Species>& dataset, const std::string& filename) {
    std::ofstream csv(filename);
    if (!csv.is_open()) return false;
    csv << "ID,Species_Name,Type,Category,Population\n";
    for (std::size_t i = 0; i < dataset.size(); ++i) {
        csv << (i + 1) << ",\"" << dataset[i].name << "\","
            << dataset[i].type << "," << dataset[i].category << ","
            << dataset[i].population << "\n";
    }
    return true;
}

static bool exportSvgChart(const std::vector<Species>& dataset,
                           long long totalPop,
                           int commonCount,
                           int endangeredCount,
                           int endemicCount,
                           const std::string& filename) {
    std::ofstream svg(filename);
    if (!svg.is_open()) return false;

    const int width = 920;
    const int barHeight = 26;
    const int barGap = 10;
    const int topOffset = 100;
    const int height = std::max(400, topOffset + static_cast<int>(dataset.size()) * (barHeight + barGap) + 70);

    long long maxPop = 1;
    for (const auto& sp : dataset) {
        maxPop = std::max(maxPop, sp.population);
    }

    svg << R"(<?xml version="1.0" encoding="UTF-8"?>)" << '\n';
    svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width
        << "\" height=\"" << height << "\" viewBox=\"0 0 " << width << " " << height << "\">\n";
    svg << "  <rect width=\"100%\" height=\"100%\" fill=\"#ffffff\"/>\n";
    svg << "  <text x=\"460\" y=\"34\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"20\" font-weight=\"bold\" fill=\"#1e293b\">"
           "Biodiversity Population &amp; Conservation Status</text>\n";
    svg << "  <text x=\"460\" y=\"56\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"13\" fill=\"#475569\">Total Species: " << dataset.size()
        << "  |  Total Population: " << totalPop
        << "  |  Common: " << commonCount
        << "  |  Endemic: " << endemicCount
        << "  |  Endangered: " << endangeredCount << "</text>\n";

    // Legend
    svg << "  <rect x=\"300\" y=\"70\" width=\"12\" height=\"12\" rx=\"2\" fill=\"#16a34a\"/>\n";
    svg << "  <text x=\"317\" y=\"80\" font-family=\"Arial, sans-serif\" font-size=\"12\" fill=\"#334155\">Common</text>\n";
    svg << "  <rect x=\"405\" y=\"70\" width=\"12\" height=\"12\" rx=\"2\" fill=\"#d97706\"/>\n";
    svg << "  <text x=\"422\" y=\"80\" font-family=\"Arial, sans-serif\" font-size=\"12\" fill=\"#334155\">Endemic</text>\n";
    svg << "  <rect x=\"508\" y=\"70\" width=\"12\" height=\"12\" rx=\"2\" fill=\"#dc2626\"/>\n";
    svg << "  <text x=\"525\" y=\"80\" font-family=\"Arial, sans-serif\" font-size=\"12\" fill=\"#334155\">Endangered</text>\n";

    const double labelX = 220.0;
    const double maxBarW = 580.0;
    for (std::size_t i = 0; i < dataset.size(); ++i) {
        const auto& sp = dataset[i];
        double y = topOffset + static_cast<double>(i) * (barHeight + barGap);
        double w = (static_cast<double>(sp.population) / static_cast<double>(maxPop)) * maxBarW;
        w = std::max(w, 4.0);

        svg << "  <text x=\"" << (labelX - 10) << "\" y=\"" << (y + 17)
            << "\" text-anchor=\"end\" font-family=\"Arial, sans-serif\" font-size=\"12\" fill=\"#1e293b\">"
            << escapeXml(sp.name) << "</text>\n";
        svg << "  <rect x=\"" << labelX << "\" y=\"" << y << "\" width=\"" << w
            << "\" height=\"" << barHeight << "\" rx=\"3\" fill=\"" << categoryColor(sp.category) << "\"/>\n";
        svg << "  <text x=\"" << (labelX + w + 8) << "\" y=\"" << (y + 17)
            << "\" font-family=\"Arial, sans-serif\" font-size=\"11\" font-weight=\"bold\" fill=\"#334155\">"
            << sp.population << " (" << escapeXml(sp.category) << ")</text>\n";
    }

    svg << "  <text x=\"460\" y=\"" << (height - 18)
        << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"10\" fill=\"#94a3b8\">ES-301 Assignment 3 - Generated by C++</text>\n";
    svg << "</svg>\n";
    return true;
}

int main() {
    std::cout << "====================================================================\n";
    std::cout << "  ES-301 Assignment 3: Biodiversity Assessment & Conservation\n";
    std::cout << "====================================================================\n\n";

    std::cout << "Choose dataset input mode:\n";
    std::cout << "  1. Use built-in local ecosystem dataset (10 plant & animal species)\n";
    std::cout << "  2. Enter a custom dataset\n";
    std::cout << "  3. Start with built-in dataset and add more species\n";
    int choice = readIntInRange("Enter choice (1-3): ", 1, 3);

    std::vector<Species> dataset;
    if (choice == 1) {
        dataset = loadDefaultDataset();
    } else if (choice == 2) {
        addCustomSpecies(dataset);
    } else {
        dataset = loadDefaultDataset();
        addCustomSpecies(dataset);
    }

    // Print Biodiversity Database Table
    std::cout << "\n====================================================================\n";
    std::cout << "                       BIODIVERSITY DATABASE\n";
    std::cout << "====================================================================\n";
    std::cout << std::left << std::setw(4) << "#"
              << std::setw(26) << "Species Name"
              << std::setw(10) << "Type"
              << std::setw(14) << "Category"
              << std::right << std::setw(12) << "Population\n";
    std::cout << std::string(66, '-') << "\n";

    long long totalPop = 0;
    int plantCount = 0, animalCount = 0;
    int commonCount = 0, endangeredCount = 0, endemicCount = 0;
    long long minPop = dataset.front().population;

    for (std::size_t i = 0; i < dataset.size(); ++i) {
        const auto& sp = dataset[i];
        std::cout << std::left << std::setw(4) << (i + 1)
                  << std::setw(26) << sp.name
                  << std::setw(10) << sp.type
                  << std::setw(14) << sp.category
                  << std::right << std::setw(12) << sp.population << "\n";
        totalPop += sp.population;
        if (sp.type == "Plant") ++plantCount; else ++animalCount;
        if (sp.category == "Common") ++commonCount;
        else if (sp.category == "Endangered") ++endangeredCount;
        else if (sp.category == "Endemic") ++endemicCount;
        minPop = std::min(minPop, sp.population);
    }
    std::cout << std::string(66, '-') << "\n";

    // Shannon-Wiener Diversity Index: H' = -sum(p_i * ln(p_i))
    double shannonH = 0.0;
    for (const auto& sp : dataset) {
        double p = static_cast<double>(sp.population) / static_cast<double>(totalPop);
        if (p > 0.0) shannonH -= p * std::log(p);
    }

    int totalSpecies = static_cast<int>(dataset.size());
    double commonPct = (static_cast<double>(commonCount) / totalSpecies) * 100.0;
    double endangeredPct = (static_cast<double>(endangeredCount) / totalSpecies) * 100.0;
    double endemicPct = (static_cast<double>(endemicCount) / totalSpecies) * 100.0;

    std::cout << "\n====================================================================\n";
    std::cout << "                   SPECIES POPULATION ANALYSIS\n";
    std::cout << "====================================================================\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Total Number of Species  : " << totalSpecies
              << " (Plants: " << plantCount << ", Animals: " << animalCount << ")\n";
    std::cout << "  Total Population         : " << totalPop << " individuals\n";
    std::cout << "  Common Species           : " << commonCount << " (" << commonPct << "%)\n";
    std::cout << "  Endemic Species          : " << endemicCount << " (" << endemicPct << "%)\n";
    std::cout << "  Endangered Species       : " << endangeredCount << " (" << endangeredPct << "%)\n";
    std::cout << "  Shannon-Wiener Index (H'): " << shannonH << "\n";

    std::cout << "  Lowest Population Species: ";
    bool first = true;
    for (const auto& sp : dataset) {
        if (sp.population == minPop) {
            if (!first) std::cout << ", ";
            std::cout << sp.name << " (" << sp.population << " individuals, " << sp.category << ")";
            first = false;
        }
    }
    std::cout << "\n";

    // ASCII Population Bar Chart
    long long maxPop = 1;
    for (const auto& sp : dataset) maxPop = std::max(maxPop, sp.population);
    std::cout << "\n--- Population Bar Chart ---\n";
    const int maxBar = 32;
    for (const auto& sp : dataset) {
        int len = static_cast<int>(std::round((static_cast<double>(sp.population) / maxPop) * maxBar));
        len = std::max(len, 1);
        std::string tag = (sp.category == "Endangered") ? "END" : (sp.category == "Endemic" ? "EDM" : "COM");
        std::cout << "  " << std::left << std::setw(23) << sp.name << " | ";
        for (int i = 0; i < len; ++i) std::cout << '#';
        std::cout << " " << sp.population << " [" << tag << "]\n";
    }
    std::cout << "  Legend: [COM] Common, [EDM] Endemic, [END] Endangered\n";

    // Dynamic Conservation Report
    std::cout << "\n====================================================================\n";
    std::cout << "                      CONSERVATION REPORT\n";
    std::cout << "====================================================================\n";
    if (endangeredPct >= 25.0) {
        std::cout << "  ALERT LEVEL: CRITICAL (" << endangeredPct << "% of species are endangered)\n";
        std::cout << "  - Establish strict protected habitats / wildlife sanctuaries immediately.\n";
        std::cout << "  - Launch captive breeding, seed-bank storage, and anti-poaching patrols.\n";
    } else if (endangeredCount > 0) {
        std::cout << "  ALERT LEVEL: MODERATE (" << endangeredPct << "% of species are endangered)\n";
        std::cout << "  - Prioritize in-situ habitat restoration for endangered populations.\n";
        std::cout << "  - Conduct quarterly population censuses and curb deforestation.\n";
    } else {
        std::cout << "  ALERT LEVEL: LOW (No endangered species currently recorded)\n";
        std::cout << "  - Maintain continuous ecological monitoring and sustainable land use.\n";
    }

    if (endemicCount > 0) {
        std::cout << "  - Protect native microhabitats for " << endemicCount
                  << " endemic species (found uniquely in this region).\n";
        std::cout << "  - Prevent invasive species introduction and habitat fragmentation.\n";
    }
    if (minPop < 25) {
        std::cout << "  - Immediate genetic & population recovery plan required for species below 25 individuals.\n";
    }
    std::cout << "  - Promote community awareness, eco-tourism controls, and biodiversity registers.\n";

    if (exportCsv(dataset, "assignment3_biodiversity.csv")) {
        std::cout << "\n[CSV Saved]   Database exported to : assignment3_biodiversity.csv\n";
    }
    if (exportSvgChart(dataset, totalPop, commonCount, endangeredCount, endemicCount,
                       "assignment3_biodiversity.svg")) {
        std::cout << "[Chart Saved] Chart exported to    : assignment3_biodiversity.svg\n";
    }

    return 0;
}
