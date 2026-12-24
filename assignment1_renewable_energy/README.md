# Programming Assignment 1: Renewable Energy Consumption and Efficiency Analysis

**Student Name:** Rishav Roshan | **Roll No.:** 0902CS251131  
**Module 1:** Introduction to Energy Science  
**Course:** ES-301 / EEES / CSE-B (July–Dec 2026)  
**Source File:** [`assignment1.cpp`](./assignment1.cpp)

## Objective
To develop a C++ program for analyzing different energy sources and calculating their contribution to sustainable (renewable) vs non-renewable energy production.

## Problem Statement
Accept energy generation/consumption data (in kWh) from five energy sources — **Coal, Petroleum, Solar, Wind, and Biomass** — classify them as renewable or non-renewable, calculate percentage contributions, identify the highest contributor, and produce a graphical comparison (ASCII bar graph + SVG bar and pie charts).

## Algorithm
1. **Start**.
2. Initialize an array/vector of five energy sources with their classifications:
   - Non-renewable: `Coal`, `Petroleum`
   - Renewable: `Solar`, `Wind`, `Biomass`
3. Set `totalEnergy = 0`, `renewableTotal = 0`, `nonRenewableTotal = 0`.
4. For each source `i` from 1 to 5:
   - Prompt the user and validate that input `energyKWh >= 0`.
   - Add `energyKWh` to `totalEnergy`.
5. For each source `i`:
   - If `totalEnergy > 0`, compute `percentage = (energyKWh / totalEnergy) * 100`; otherwise set `percentage = 0`.
   - If the source is renewable, add `energyKWh` to `renewableTotal`; else add to `nonRenewableTotal`.
6. Find the maximum energy value `maxEnergy` among all five sources and identify all source(s) matching `maxEnergy`.
7. Display a formatted summary table showing Source, Category, Energy (kWh), and Contribution (%).
8. Display total renewable energy, total non-renewable energy, their percentage shares, maximum contributor(s), and a sustainability rating (`High` ≥ 70%, `Moderate` 40–69.9%, `Low` < 40%).
9. Render an ASCII horizontal bar graph and a renewable vs non-renewable stacked share bar in the terminal.
10. Export a standalone SVG file (`assignment1_chart.svg`) containing both a bar chart and a pie chart.
11. **Stop**.

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B["Initialize 5 Energy Sources<br/>(Coal, Petroleum, Solar, Wind, Biomass)"]
    B --> C["Input energy (kWh) for each source<br/>Validate >= 0"]
    C --> D["Compute totalEnergy = sum of all 5 sources"]
    D --> E{"totalEnergy > 0?"}
    E -- Yes --> F["For each source:<br/>percentage = (energy / totalEnergy) * 100"]
    E -- No --> G["Set all percentages = 0"]
    F --> H["Sum renewableTotal and nonRenewableTotal"]
    G --> H
    H --> I["Find maximum contributor(s)"]
    I --> J["Evaluate sustainability rating<br/>(High / Moderate / Low)"]
    J --> K["Display summary table & ASCII bar graph"]
    K --> L["Export Bar & Pie chart to assignment1_chart.svg"]
    L --> M([End])
```

## Compile and Run
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 assignment1.cpp -o assignment1
./assignment1
```

## Sample Input
```text
Coal (kWh): 450
Petroleum (kWh): 300
Solar (kWh): 520
Wind (kWh): 380
Biomass (kWh): 150
```

## Sample Output
```text
====================================================================
                    ENERGY CONSUMPTION SUMMARY
====================================================================
Source       Category            Energy (kWh)   Contribution (%)
------------------------------------------------------------------
Coal         Non-Renewable             450.00             25.00%
Petroleum    Non-Renewable             300.00             16.67%
Solar        Renewable                 520.00             28.89%
Wind         Renewable                 380.00             21.11%
Biomass      Renewable                 150.00              8.33%
------------------------------------------------------------------
TOTAL                                 1800.00            100.00%

--- Category Totals & Sustainability Summary ---
  Total Renewable Energy     : 1050.00 kWh (58.33%)
  Total Non-Renewable Energy : 750.00 kWh (41.67%)
  Maximum Contributor(s)     : Solar (520.00 kWh, 28.89%)
  Sustainability Rating      : Moderate (Transitioning toward renewables)

--- Graphical Comparison: Percentage Contribution (Bar Graph) ---

Coal        | ################################### 25.00% (450.00 kWh)
Petroleum   | ####################### 16.67% (300.00 kWh)
Solar       | ######################################## 28.89% (520.00 kWh)
Wind        | ############################# 21.11% (380.00 kWh)
Biomass     | ############ 8.33% (150.00 kWh)
            +------------------------------------------>
             0% (scaled relative to max contributor: 28.89%)

--- Renewable vs Non-Renewable Share ---
[RRRRRRRRRRRRRRRRRRRRRRRNNNNNNNNNNNNNNNNN]
  R = Renewable     : 58.33%
  N = Non-Renewable : 41.67%

[Chart Saved] Bar & Pie chart exported to: assignment1_chart.svg
```

## Generated Chart
![Renewable Energy Bar and Pie Chart](./assignment1_chart.svg)

## Conclusion
The program successfully classifies five major energy sources into renewable and non-renewable categories, computes exact percentage contributions, highlights the dominant energy source (Solar at 28.89% in the sample run), and visualizes the energy mix using both terminal ASCII graphs and an exported SVG bar and pie chart. This clearly demonstrates how transitioning from fossil fuels to renewable sources improves overall sustainability.
