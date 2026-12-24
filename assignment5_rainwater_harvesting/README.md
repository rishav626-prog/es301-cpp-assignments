# Programming Assignment 5: Rainwater Harvesting and Water Conservation Calculator

**Student Name:** Rishav Roshan | **Roll No.:** 0902CS251131  
**Module 5:** Social Issues and the Environment  
**Course:** ES-301 / EEES / CSE-B (July–Dec 2026)  
**Source File:** [`assignment5.cpp`](./assignment5.cpp)

## Objective
To develop a water conservation calculator in C++ that estimates rainwater harvesting potential and promotes sustainable water management for a residential building or college campus.

## Problem Statement
Accept rooftop area (`A` in m²), annual rainfall (`R` in mm), collection efficiency (`C` as a decimal), number of people, and daily water consumption per person (litres/day). Compute rainwater harvested using `V = A × R × C / 1000`, compute annual demand, estimate the percentage of demand fulfilled, and suggest suitable water conservation measures.

## Algorithm
1. **Start**.
2. Display typical rooftop collection efficiencies (`Concrete/RCC: 0.80–0.90`, `Tiled/Metal: 0.75–0.85`).
3. Input and validate:
   - Rooftop area `A > 0` (m²)
   - Annual rainfall `R > 0` (mm)
   - Collection efficiency `C` in `[0.01, 1.00]`
   - Number of people `N > 0`
   - Daily water consumption per person `D > 0` (litres/day)
4. Compute potential rainwater harvested:
   - `harvestedM3 = (A * R * C) / 1000`
   - `harvestedLitres = harvestedM3 * 1000`
5. Compute annual water demand (for 365 days):
   - `annualDemandLitres = N * D * 365`
   - `annualDemandM3 = annualDemandLitres / 1000`
6. Compute coverage and balance:
   - `fulfilledPct = (harvestedM3 / annualDemandM3) * 100`
   - `balanceM3 = harvestedM3 - annualDemandM3` (surplus if ≥ 0, deficit if < 0)
   - `daysSupply = harvestedLitres / (N * D)`
7. Display the water-saving analysis summary and an ASCII bar comparison of harvested volume vs annual demand.
8. Print tailored conservation recommendations based on the coverage tier (`≥ 100%`, `50–99.9%`, `< 50%`).
9. Export a visual comparison bar chart and coverage donut gauge to `assignment5_rainwater.svg`.
10. **Stop**.

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B["Input Area A (m²), Rainfall R (mm),<br/>Efficiency C (0.01-1.00)"]
    B --> C["Input People N & Daily Demand D (L/person/day)"]
    C --> D["Calculate Rainwater Harvested:<br/>V = A * R * C / 1000 (m³)"]
    D --> E["Calculate Annual Demand:<br/>Demand = (N * D * 365) / 1000 (m³)"]
    E --> F["Calculate % Fulfilled, Days of Supply<br/>& Surplus/Deficit Balance"]
    F --> G["Display Analysis Summary & ASCII Bar Chart"]
    G --> H{"Coverage >= 100%?"}
    H -- Yes --> I["Suggest Storage Tanks, Filtration<br/>& Groundwater Recharge Pits"]
    H -- No --> J{"Coverage >= 50%?"}
    J -- Yes --> K["Suggest Dry-Season Cisterns &<br/>Low-Flow Fixtures"]
    J -- No --> L["Suggest Greywater Recycling &<br/>Expanded Catchment"]
    I --> M["Export Chart to assignment5_rainwater.svg"]
    K --> M
    L --> M
    M --> N([End])
```

## Compile and Run
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 assignment5.cpp -o assignment5
./assignment5
```

## Sample Input
```text
Rooftop area A (in square metres, m^2)          : 500
Annual rainfall R (in millimetres, mm)          : 1200
Collection efficiency C (decimal, 0.01 - 1.00)  : 0.85
Number of people (residents/campus users)       : 12
Daily water consumption per person (litres/day) : 135
```

## Sample Output
```text
====================================================================
          RAINWATER HARVESTING & WATER-SAVING ANALYSIS
====================================================================
  Formula Applied            : V = A * R * C / 1000
  Inputs                     : A = 500.00 m^2, R = 1200.00 mm, C = 0.85
--------------------------------------------------------------------
  Potential Rainwater Harvest: 510.00 m^3/year (510000.00 litres/year)
  Annual Water Demand        : 591.30 m^3/year (591300.00 litres/year)
  Demand Fulfilled           : 86.25%
  Equivalent Days of Supply  : 314.81 days/year
  Net Annual Balance         : DEFICIT of 81.30 m^3 (81300.00 litres)

--- Visual Comparison: Harvested vs Annual Demand ---
  Harvested : ################################### 510.00 m^3
  Demand    : ======================================== 591.30 m^3

====================================================================
                 SUGGESTED WATER CONSERVATION MEASURES
====================================================================
  Status: High Potential (86.25% of demand covered)
  - Size cisterns to bridge dry-season months and maximize monsoon capture.
  - Pair harvested water with low-flow aerators/dual-flush toilets to push coverage higher.
  - Fix leaking taps and pipes promptly; a single dripping tap wastes >15 L/day.
  - Use drip irrigation and native drought-tolerant plants in landscaping.
  - Install water meters and promote conservation awareness among all occupants.

[Chart Saved] Water balance chart exported to: assignment5_rainwater.svg
```

## Generated Chart
![Rainwater Harvesting vs Annual Water Demand](./assignment5_rainwater.svg)

## Conclusion
For a 500 m² rooftop receiving 1200 mm annual rainfall at 85% efficiency, rainwater harvesting captures **510 m³ (510,000 litres)** per year—meeting **86.25%** of the annual demand for 12 residents (314.8 days of supply). Pairing rainwater harvesting with simple conservation measures like low-flow fixtures and leak prevention can bridge the remaining deficit and move buildings close to water self-sufficiency.
