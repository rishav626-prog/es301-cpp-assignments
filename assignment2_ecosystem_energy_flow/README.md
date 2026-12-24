# Programming Assignment 2: Ecosystem Analysis — Food Chain and Energy Flow

**Student Name:** Rishav Roshan | **Roll No.:** 0902CS251131  
**Module 2:** Ecosystems  
**Course:** ES-301 / EEES / CSE-B (July–Dec 2026)  
**Source File:** [`assignment2.cpp`](./assignment2.cpp)

## Objective
To understand and simulate energy flow through successive trophic levels of an ecosystem using Lindeman's 10% energy transfer law in C++.

## Problem Statement
Simulate energy transfer through **Producers → Primary Consumers → Secondary Consumers → Tertiary Consumers** for two different ecosystems (such as Forest and Grassland), display tabular distributions and graphical representations, and perform a comparative analysis.

## Algorithm
1. **Start**.
2. Read the name and initial producer energy `E0 > 0` (in Joules) for Ecosystem 1 (e.g., Forest).
3. Read the name and initial producer energy `E0 > 0` (in Joules) for Ecosystem 2 (e.g., Grassland).
4. For each ecosystem, iterate over the 4 trophic levels (`Producers`, `Primary Consumers`, `Secondary Consumers`, `Tertiary Consumers`):
   - Set `availableEnergy = current`.
   - Set `percentOfProducer = (current / E0) * 100`.
   - If the level is not the apex (Tertiary):
     - `transferredToNext = current * 0.10` (10% energy transfer law).
     - `energyLost = current - transferredToNext` (90% lost as heat/metabolism).
   - Else (Tertiary / Apex level):
     - No higher consumer level; remaining energy dissipates via respiration/decomposition.
   - Update `current = current * 0.10`.
5. Print formatted energy distribution tables for both ecosystems.
6. Render ASCII ecological energy pyramids for both ecosystems showing values and percentages.
7. Compute and print a side-by-side comparative table showing each level's energy in both ecosystems, their difference, and their ratio.
8. Export a standalone SVG chart (`assignment2_energy_flow.svg`) displaying a log10-scaled grouped bar chart and a conceptual trophic energy pyramid.
9. **Stop**.

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B["Input Ecosystem 1 name & E0 (> 0)<br/>Input Ecosystem 2 name & E0 (> 0)"]
    B --> C["Simulate Ecosystem 1 & 2:<br/>Start at Producers (current = E0)"]
    C --> D{"More trophic levels?"}
    D -- Yes --> E["Record availableEnergy = current<br/>% of E0 = (current / E0) * 100"]
    E --> F{"Is Apex level?"}
    F -- No --> G["transferred = current * 0.10<br/>lost = current * 0.90"]
    F -- Yes --> H["transferred = N/A (Apex)<br/>lost = current (to decomposers/heat)"]
    G --> I["current = current * 0.10"]
    H --> D
    I --> D
    D -- No --> J["Display energy distribution tables"]
    J --> K["Render ASCII energy pyramids"]
    K --> L["Compare Ecosystem 1 vs Ecosystem 2<br/>(difference & ratio per level)"]
    L --> M["Export chart to assignment2_energy_flow.svg"]
    M --> N([End])
```

## Compile and Run
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 assignment2.cpp -o assignment2
./assignment2
```

## Sample Input
```text
Ecosystem 1 Name: Forest
Initial Producer Energy E0 (Joules): 50000
Ecosystem 2 Name: Grassland
Initial Producer Energy E0 (Joules): 20000
```

## Sample Output
```text
====================================================================
                   ENERGY DISTRIBUTION TABLES
====================================================================
--- Ecosystem: Forest ---
Trophic Level          Available (J) Transferred (J)      Lost (J)   % of E0
-----------------------------------------------------------------------------
Producers                   50000.00         5000.00      45000.00    100.00%
Primary Consumers            5000.00          500.00       4500.00     10.00%
Secondary Consumers           500.00           50.00        450.00      1.00%
Tertiary Consumers             50.00      N/A (Apex)         50.00      0.10%
-----------------------------------------------------------------------------
Total Energy Across Trophic Levels (sum): 55550.00 J
Total Energy Lost Across Food Chain     : 50000.00 J (100% of E0 eventually dissipated)
Note: 90% is lost at each transfer (metabolism/heat); apex energy dissipates to decomposers/heat.

--- Ecosystem: Grassland ---
Trophic Level          Available (J) Transferred (J)      Lost (J)   % of E0
-----------------------------------------------------------------------------
Producers                   20000.00         2000.00      18000.00    100.00%
Primary Consumers            2000.00          200.00       1800.00     10.00%
Secondary Consumers           200.00           20.00        180.00      1.00%
Tertiary Consumers             20.00      N/A (Apex)         20.00      0.10%
-----------------------------------------------------------------------------
Total Energy Across Trophic Levels (sum): 22220.00 J
Total Energy Lost Across Food Chain     : 20000.00 J (100% of E0 eventually dissipated)
Note: 90% is lost at each transfer (metabolism/heat); apex energy dissipates to decomposers/heat.

====================================================================
                GRAPHICAL REPRESENTATION (ASCII)
====================================================================
  Energy Pyramid (Log10 Visual Scale) - Forest:
  ########################################  Producers            50000.00 J (100.00%)
       ##############################       Primary Consumers    5000.00 J (10.00%)
            ####################            Secondary Consumers  500.00 J (1.00%)
                 ##########                 Tertiary Consumers   50.00 J (0.10%)

  Energy Pyramid (Log10 Visual Scale) - Grassland:
  ########################################  Producers            20000.00 J (100.00%)
       ##############################       Primary Consumers    2000.00 J (10.00%)
            ####################            Secondary Consumers  200.00 J (1.00%)
                 ##########                 Tertiary Consumers   20.00 J (0.10%)

====================================================================
          COMPARATIVE ANALYSIS: Forest vs Grassland
====================================================================
Trophic Level             Forest (J)  Grassland (J)  Difference (J)    Ratio
-----------------------------------------------------------------------------
Producers                   50000.00       20000.00        30000.00     2.50x
Primary Consumers            5000.00        2000.00         3000.00     2.50x
Secondary Consumers           500.00         200.00          300.00     2.50x
Tertiary Consumers             50.00          20.00           30.00     2.50x
-----------------------------------------------------------------------------
Higher Energy Ecosystem : Forest (2.50x more producer energy than Grassland)

[Chart Saved] Energy flow chart exported to: assignment2_energy_flow.svg
```

## Generated Chart
![Ecosystem Energy Flow Comparison](./assignment2_energy_flow.svg)

## Conclusion
This simulation illustrates Lindeman's 10% law clearly: only 10% of energy moves from one trophic level to the next while 90% is lost through metabolic processes and heat. Consequently, tertiary consumers receive just 0.1% of the initial producer energy, explaining why food chains rarely exceed 4–5 levels and why higher-productivity ecosystems (like forests compared to grasslands) sustain proportionally more energy at every level.
