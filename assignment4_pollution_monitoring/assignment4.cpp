#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

struct PollutionMetric {
    std::string name;
    std::string measuredStr;
    std::string safeRange;
    std::string status;
    double severityIndex; // Normalized pollution index: 0 = clean, 50 = threshold, 100+ = severe
    std::string color;
};

static double readDoubleInRange(const std::string& prompt, double minVal, double maxVal) {
    double val = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val && val >= minVal && val <= maxVal && std::isfinite(val)) {
            return val;
        }
        std::cout << "  [Error] Please enter a valid number between " << minVal << " and " << maxVal << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

static std::string formatFixed(double value, int precision = 2) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(precision) << value;
    return oss.str();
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

// India CPCB Air Quality Index classification
static std::string classifyAqi(double aqi) {
    if (aqi <= 50.0) return "Good";
    if (aqi <= 100.0) return "Satisfactory";
    if (aqi <= 200.0) return "Moderate";
    if (aqi <= 300.0) return "Poor";
    if (aqi <= 400.0) return "Very Poor";
    return "Severe";
}

static std::string severityColor(double idx) {
    if (idx <= 30.0) return "#16a34a"; // Safe
    if (idx <= 50.0) return "#eab308"; // Near limit
    if (idx <= 75.0) return "#f97316"; // Elevated
    return "#dc2626";                  // Critical
}

static bool exportSvgChart(const std::vector<PollutionMetric>& metrics,
                           const std::string& mostPolluted,
                           const std::string& filename) {
    std::ofstream svg(filename);
    if (!svg.is_open()) return false;

    const int width = 900;
    const int height = 430;
    svg << R"(<?xml version="1.0" encoding="UTF-8"?>)" << '\n';
    svg << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width
        << "\" height=\"" << height << "\" viewBox=\"0 0 " << width << " " << height << "\">\n";
    svg << "  <rect width=\"100%\" height=\"100%\" fill=\"#ffffff\"/>\n";
    svg << "  <text x=\"450\" y=\"34\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"20\" font-weight=\"bold\" fill=\"#1e293b\">"
           "Environmental Pollution Severity Comparison</text>\n";
    svg << "  <text x=\"450\" y=\"56\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"13\" fill=\"#475569\">Normalized Pollution Index (0 = Clean, 50 = Safe Limit, "
           "100+ = Severe)  |  Highest: " << escapeXml(mostPolluted) << "</text>\n";

    const double chartLeft = 80.0;
    const double chartTop = 95.0;
    const double chartWidth = 740.0;
    const double chartHeight = 240.0;
    const double baseY = chartTop + chartHeight;

    double maxIdx = 100.0;
    for (const auto& m : metrics) {
        maxIdx = std::max(maxIdx, m.severityIndex);
    }
    double yAxisMax = std::ceil(maxIdx / 25.0) * 25.0;

    // Grid lines
    for (int i = 0; i <= 4; ++i) {
        double val = yAxisMax * (i / 4.0);
        double y = baseY - (i / 4.0) * chartHeight;
        svg << "  <line x1=\"" << chartLeft << "\" y1=\"" << y << "\" x2=\""
            << (chartLeft + chartWidth) << "\" y2=\"" << y
            << "\" stroke=\"#e2e8f0\" stroke-width=\"1\"/>\n";
        svg << "  <text x=\"" << (chartLeft - 8) << "\" y=\"" << (y + 4)
            << "\" text-anchor=\"end\" font-family=\"Arial, sans-serif\" font-size=\"11\" fill=\"#64748b\">"
            << formatFixed(val, 0) << "</text>\n";
    }

    // Safe limit dashed line at index 50
    double limitY = baseY - (50.0 / yAxisMax) * chartHeight;
    svg << "  <line x1=\"" << chartLeft << "\" y1=\"" << limitY << "\" x2=\""
        << (chartLeft + chartWidth) << "\" y2=\"" << limitY
        << "\" stroke=\"#dc2626\" stroke-width=\"1.5\" stroke-dasharray=\"6,4\"/>\n";
    svg << "  <text x=\"" << (chartLeft + chartWidth - 4) << "\" y=\"" << (limitY - 6)
        << "\" text-anchor=\"end\" font-family=\"Arial, sans-serif\" font-size=\"10\" "
           "font-weight=\"bold\" fill=\"#dc2626\">Permissible Threshold (Index = 50)</text>\n";

    // Axes
    svg << "  <line x1=\"" << chartLeft << "\" y1=\"" << chartTop << "\" x2=\""
        << chartLeft << "\" y2=\"" << baseY << "\" stroke=\"#334155\" stroke-width=\"1.5\"/>\n";
    svg << "  <line x1=\"" << chartLeft << "\" y1=\"" << baseY << "\" x2=\""
        << (chartLeft + chartWidth) << "\" y2=\"" << baseY << "\" stroke=\"#334155\" stroke-width=\"1.5\"/>\n";

    double slotW = chartWidth / static_cast<double>(metrics.size());
    double barW = slotW * 0.52;
    for (std::size_t i = 0; i < metrics.size(); ++i) {
        const auto& m = metrics[i];
        double h = (m.severityIndex / yAxisMax) * chartHeight;
        h = std::max(h, 2.0);
        double x = chartLeft + i * slotW + (slotW - barW) / 2.0;
        double y = baseY - h;
        svg << "  <rect x=\"" << x << "\" y=\"" << y << "\" width=\"" << barW
            << "\" height=\"" << h << "\" rx=\"3\" fill=\"" << m.color << "\"/>\n";
        svg << "  <text x=\"" << (x + barW / 2.0) << "\" y=\"" << (y - 6)
            << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"11\" "
               "font-weight=\"bold\" fill=\"#1e293b\">" << formatFixed(m.severityIndex, 1) << "</text>\n";
        svg << "  <text x=\"" << (x + barW / 2.0) << "\" y=\"" << (baseY + 18)
            << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"12\" fill=\"#334155\">"
            << escapeXml(m.name) << "</text>\n";
        svg << "  <text x=\"" << (x + barW / 2.0) << "\" y=\"" << (baseY + 34)
            << "\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" font-size=\"10\" fill=\"#64748b\">"
            << escapeXml(m.measuredStr) << "</text>\n";
    }

    // Legend
    svg << "  <rect x=\"210\" y=\"382\" width=\"12\" height=\"12\" rx=\"2\" fill=\"#16a34a\"/>\n";
    svg << "  <text x=\"227\" y=\"392\" font-family=\"Arial, sans-serif\" font-size=\"11\" fill=\"#334155\">Safe (0-30)</text>\n";
    svg << "  <rect x=\"325\" y=\"382\" width=\"12\" height=\"12\" rx=\"2\" fill=\"#eab308\"/>\n";
    svg << "  <text x=\"342\" y=\"392\" font-family=\"Arial, sans-serif\" font-size=\"11\" fill=\"#334155\">Moderate (31-50)</text>\n";
    svg << "  <rect x=\"465\" y=\"382\" width=\"12\" height=\"12\" rx=\"2\" fill=\"#f97316\"/>\n";
    svg << "  <text x=\"482\" y=\"392\" font-family=\"Arial, sans-serif\" font-size=\"11\" fill=\"#334155\">Elevated (51-75)</text>\n";
    svg << "  <rect x=\"600\" y=\"382\" width=\"12\" height=\"12\" rx=\"2\" fill=\"#dc2626\"/>\n";
    svg << "  <text x=\"617\" y=\"392\" font-family=\"Arial, sans-serif\" font-size=\"11\" fill=\"#334155\">Critical (&gt;75)</text>\n";

    svg << "  <text x=\"450\" y=\"416\" text-anchor=\"middle\" font-family=\"Arial, sans-serif\" "
           "font-size=\"10\" fill=\"#94a3b8\">ES-301 Assignment 4 - Generated by C++</text>\n";
    svg << "</svg>\n";
    return true;
}

int main() {
    std::cout << "====================================================================\n";
    std::cout << "  ES-301 Assignment 4: Environmental Pollution Monitoring & Analysis\n";
    std::cout << "====================================================================\n\n";

    std::cout << "Enter environmental monitoring readings:\n";
    double aqi = readDoubleInRange("  Air Quality Index (AQI, 0-1000)         : ", 0.0, 1000.0);
    double ph = readDoubleInRange("  Water pH (0.0-14.0)                     : ", 0.0, 14.0);
    double turbidity = readDoubleInRange("  Water Turbidity (NTU, >= 0)             : ", 0.0, 1000.0);
    double doLevel = readDoubleInRange("  Dissolved Oxygen (mg/L, 0-20)           : ", 0.0, 20.0);
    double noiseDb = readDoubleInRange("  Noise Level (dB, 0-200)                 : ", 0.0, 200.0);
    double noiseLimit = readDoubleInRange("  Permissible Noise Limit (dB, 1-200)     : ", 1.0, 200.0);

    // 1. Air Quality analysis (India CPCB standard)
    std::string aqiCategory = classifyAqi(aqi);
    // Index: AQI=100 (upper Satisfactory) maps to 50; AQI=200 -> 100
    double aqiSeverity = (aqi / 100.0) * 50.0;

    // 2. Water pH analysis (normal range: 6.5 - 8.5, neutral center = 7.5)
    bool phNormal = (ph >= 6.5 && ph <= 8.5);
    std::string phStatus = phNormal ? "Normal" : (ph < 6.5 ? "Too Acidic" : "Too Alkaline");
    double phDeviation = std::fabs(ph - 7.5);
    // At boundary 6.5 or 8.5, deviation = 1.0 -> index = 50
    double phSeverity = phDeviation * 50.0;

    // 3. Water Turbidity analysis (BIS/WHO acceptable drinking limit: <= 5 NTU)
    bool turbNormal = (turbidity <= 5.0);
    std::string turbStatus = turbNormal ? "Acceptable" : "Excessive Turbidity";
    double turbSeverity = (turbidity / 5.0) * 50.0;

    // 4. Dissolved Oxygen analysis (healthy aquatic life: >= 5.0 mg/L; ideal saturation >= 8.0 mg/L)
    bool doNormal = (doLevel >= 5.0);
    std::string doStatus = (doLevel >= 6.5) ? "Healthy" : (doLevel >= 5.0 ? "Borderline Safe" : "Low / Polluted");
    // At 8.0 mg/L -> 0; at 5.0 mg/L -> 50; below 5.0 climbs sharply
    double doSeverity = 0.0;
    if (doLevel < 8.0) {
        doSeverity = ((8.0 - doLevel) / 3.0) * 50.0;
    }

    // 5. Noise Pollution analysis (compared against user-defined permissible limit)
    double noiseDiff = noiseDb - noiseLimit;
    bool noiseNormal = (noiseDb <= noiseLimit);
    std::string noiseStatus = noiseNormal ? "Within Limit" : "Exceeds Limit";
    // At noiseDb == noiseLimit -> index = 50
    double noiseSeverity = (noiseDb / noiseLimit) * 50.0;

    std::vector<PollutionMetric> metrics = {
        {"Air (AQI)",    formatFixed(aqi, 0) + " AQI",      "0-100",        aqiCategory, aqiSeverity,   severityColor(aqiSeverity)},
        {"Water pH",     formatFixed(ph, 2),                "6.5-8.5",      phStatus,    phSeverity,    severityColor(phSeverity)},
        {"Turbidity",    formatFixed(turbidity, 2) + " NTU","<= 5.0 NTU",   turbStatus,  turbSeverity,  severityColor(turbSeverity)},
        {"Dissolved O2", formatFixed(doLevel, 2) + " mg/L", ">= 5.0 mg/L",  doStatus,    doSeverity,    severityColor(doSeverity)},
        {"Noise Level",  formatFixed(noiseDb, 1) + " dB",   "<= " + formatFixed(noiseLimit, 1) + " dB", noiseStatus, noiseSeverity, severityColor(noiseSeverity)}
    };

    // Identify most polluted parameter
    double maxSeverity = -1.0;
    for (const auto& m : metrics) {
        maxSeverity = std::max(maxSeverity, m.severityIndex);
    }
    std::string mostPollutedNames;
    for (const auto& m : metrics) {
        if (std::fabs(m.severityIndex - maxSeverity) < 1e-6) {
            if (!mostPollutedNames.empty()) mostPollutedNames += ", ";
            mostPollutedNames += m.name;
        }
    }

    std::cout << "\n====================================================================\n";
    std::cout << "               ENVIRONMENTAL POLLUTION ANALYSIS REPORT\n";
    std::cout << "====================================================================\n";
    std::cout << std::left << std::setw(14) << "Parameter"
              << std::setw(14) << "Measured"
              << std::setw(14) << "Safe Range"
              << std::setw(20) << "Status"
              << std::right << std::setw(10) << "Index\n";
    std::cout << std::string(72, '-') << "\n";

    std::cout << std::fixed << std::setprecision(1);
    for (const auto& m : metrics) {
        std::cout << std::left << std::setw(14) << m.name
                  << std::setw(14) << m.measuredStr
                  << std::setw(14) << m.safeRange
                  << std::setw(20) << m.status
                  << std::right << std::setw(10) << m.severityIndex << "\n";
    }
    std::cout << std::string(72, '-') << "\n";
    std::cout << "Normalized Severity Scale: 0 = Clean | 50 = Safe Limit | >50 = Polluted\n";
    std::cout << "Noise vs Permissible Limit: " << (noiseDiff >= 0.0 ? "+" : "")
              << noiseDiff << " dB (" << ((noiseDb / noiseLimit) * 100.0) << "% of limit)\n";
    std::cout << "Water pH Check (6.5-8.5)  : " << (phNormal ? "YES - Within normal range" : "NO - Outside normal range") << "\n";
    std::cout << "Most Polluted Parameter(s): " << mostPollutedNames
              << " (Index: " << maxSeverity << ")\n";

    // ASCII comparison chart
    std::cout << "\n--- Graphical Comparison: Normalized Pollution Index ---\n\n";
    double scaleMax = std::max(100.0, maxSeverity);
    const int maxWidth = 40;
    int thresholdPos = static_cast<int>(std::round((50.0 / scaleMax) * maxWidth));
    for (const auto& m : metrics) {
        int len = static_cast<int>(std::round((m.severityIndex / scaleMax) * maxWidth));
        len = std::clamp(len, 0, maxWidth);
        std::cout << "  " << std::left << std::setw(13) << m.name << " | ";
        for (int i = 0; i < maxWidth; ++i) {
            if (i < len) std::cout << '#';
            else if (i == thresholdPos) std::cout << '|';
            else std::cout << ' ';
        }
        std::cout << " " << std::setw(5) << std::right << m.severityIndex
                  << " (" << m.status << ")\n";
    }
    std::cout << std::string(18, ' ') << std::string(thresholdPos, ' ') << "^ Safe limit (50)\n";

    // Prevention & Control Measures
    std::cout << "\n====================================================================\n";
    std::cout << "              SUGGESTED PREVENTION & CONTROL MEASURES\n";
    std::cout << "====================================================================\n";
    bool anyIssue = false;
    if (aqi > 100.0) {
        anyIssue = true;
        std::cout << "  [Air Quality - " << aqiCategory << "]\n";
        std::cout << "   - Shift to public transit, EVs, and renewable power generation.\n";
        std::cout << "   - Enforce industrial emission scrubbers and dust control at sites.\n";
    }
    if (!phNormal) {
        anyIssue = true;
        std::cout << "  [Water pH - " << phStatus << "]\n";
        std::cout << "   - Neutralize acidic/alkaline industrial effluents before discharge.\n";
        std::cout << "   - Monitor chemical runoff and adopt lime/acid dosing treatment.\n";
    }
    if (!turbNormal) {
        anyIssue = true;
        std::cout << "  [Water Turbidity - High]\n";
        std::cout << "   - Use coagulation, sedimentation, and sand filtration before supply.\n";
        std::cout << "   - Prevent soil erosion via vegetative buffers along waterways.\n";
    }
    if (!doNormal) {
        anyIssue = true;
        std::cout << "  [Dissolved Oxygen - Low]\n";
        std::cout << "   - Treat organic sewage in STPs to lower Biochemical Oxygen Demand.\n";
        std::cout << "   - Install aerators and stop agricultural fertilizer runoff.\n";
    }
    if (!noiseNormal) {
        anyIssue = true;
        std::cout << "  [Noise Pollution - Exceeds Limit]\n";
        std::cout << "   - Enforce no-horn zones, acoustic barriers, and equipment silencers.\n";
        std::cout << "   - Restrict high-decibel construction and loudspeakers during night hours.\n";
    }
    if (!anyIssue) {
        std::cout << "  All monitored parameters are currently within permissible limits!\n";
        std::cout << "   - Continue periodic monitoring, waste segregation, and green cover upkeep.\n";
    }

    const std::string svgFile = "assignment4_pollution.svg";
    if (exportSvgChart(metrics, mostPollutedNames, svgFile)) {
        std::cout << "\n[Chart Saved] Pollution comparison chart exported to: " << svgFile << "\n";
    } else {
        std::cout << "\n[Warning] Could not write SVG chart file: " << svgFile << "\n";
    }

    return 0;
}
