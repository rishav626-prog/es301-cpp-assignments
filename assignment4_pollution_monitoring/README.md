# Programming Assignment 4: Environmental Pollution Monitoring and Analysis

**Student Name:** Rishav Roshan | **Roll No.:** 0902CS251131  
**Module 4:** Environmental Pollution  
**Course:** ES-301 / EEES / CSE-B (July–Dec 2026)  
**Source File:** [`assignment4.cpp`](./assignment4.cpp)

## Objective
To analyze environmental pollution parameters (air quality, water quality, and noise levels), identify the most polluted parameter, compare levels graphically, and suggest appropriate control measures using C++.

## Problem Statement
Accept air quality index (AQI), water quality parameters (pH, turbidity in NTU, dissolved oxygen in mg/L), noise level (dB), and a user-defined permissible noise limit (dB). Classify AQI values, check water pH against the normal range (6.5–8.5), compare noise with the permissible limit, identify the most polluted parameter, generate graphs, and recommend prevention and control measures.

## Algorithm
1. **Start**.
2. Input and validate environmental readings:
   - `AQI` (0–1000)
   - `Water pH` (0.0–14.0)
   - `Turbidity` in NTU (≥ 0)
   - `Dissolved Oxygen` in mg/L (0–20)
   - `Noise Level` in dB (0–200) and `Permissible Noise Limit` in dB (1–200)
3. Classify `AQI` using India's CPCB categories (`Good` 0–50, `Satisfactory` 51–100, `Moderate` 101–200, `Poor` 201–300, `Very Poor` 301–400, `Severe` > 400).
4. Check if `6.5 <= pH <= 8.5` (`Normal`, else `Too Acidic` or `Too Alkaline`), turbidity (`<= 5.0 NTU`), dissolved oxygen (`>= 5.0 mg/L`), and noise (`<= limit`).
5. Compute a normalized **Severity Index** for each parameter so different units can be compared fairly (`0` = clean, `50` = permissible safe limit, `> 50` = polluted):
   - Air (AQI): `(AQI / 100) * 50`
   - Water pH: `|pH - 7.5| * 50`
   - Turbidity: `(turbidity / 5.0) * 50`
   - Dissolved O₂: `max(0, (8.0 - DO) / 3.0 * 50)`
   - Noise Level: `(noiseDb / noiseLimit) * 50`
6. Find the parameter(s) with the highest severity index and flag as the most polluted.
7. Display the formatted analysis report and ASCII normalized comparison chart with the safe threshold marker at index 50.
8. Print tailored prevention and control measures for every parameter exceeding safe limits (or maintenance advice if all are safe).
9. Export the color-coded comparison chart to `assignment4_pollution.svg`.
10. **Stop**.

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B["Input AQI, pH, Turbidity, DO,<br/>Noise Level & Permissible Limit"]
    B --> C["Classify AQI (CPCB Standard)"]
    C --> D["Check pH (6.5-8.5), Turbidity (<=5 NTU),<br/>DO (>=5 mg/L), Noise (<= Limit)"]
    D --> E["Compute Normalized Severity Index<br/>(0 = Clean, 50 = Limit, >50 = Polluted)"]
    E --> F["Identify Most Polluted Parameter(s)"]
    F --> G["Display Analysis Report &<br/>ASCII Comparison Graph"]
    G --> H["Display Tailored Prevention &<br/>Control Measures"]
    H --> I["Export Chart to assignment4_pollution.svg"]
    I --> J([End])
```

## Compile and Run
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 assignment4.cpp -o assignment4
./assignment4
```

## Sample Input
```text
Air Quality Index (AQI, 0-1000)         : 215
Water pH (0.0-14.0)                     : 6.2
Water Turbidity (NTU, >= 0)             : 8.5
Dissolved Oxygen (mg/L, 0-20)           : 4.2
Noise Level (dB, 0-200)                 : 72
Permissible Noise Limit (dB, 1-200)     : 55
```

## Sample Output
```text
====================================================================
               ENVIRONMENTAL POLLUTION ANALYSIS REPORT
====================================================================
Parameter     Measured      Safe Range    Status                  Index
------------------------------------------------------------------------
Air (AQI)     215 AQI       0-100         Poor                     107.5
Water pH      6.20          6.5-8.5       Too Acidic                65.0
Turbidity     8.50 NTU      <= 5.0 NTU    Excessive Turbidity       85.0
Dissolved O2  4.20 mg/L     >= 5.0 mg/L   Low / Polluted            63.3
Noise Level   72.0 dB       <= 55.0 dB    Exceeds Limit             65.5
------------------------------------------------------------------------
Normalized Severity Scale: 0 = Clean | 50 = Safe Limit | >50 = Polluted
Noise vs Permissible Limit: +17.0 dB (130.9% of limit)
Water pH Check (6.5-8.5)  : NO - Outside normal range
Most Polluted Parameter(s): Air (AQI) (Index: 107.5)

--- Graphical Comparison: Normalized Pollution Index ---

  Air (AQI)     | ######################################## 107.5 (Poor)
  Water pH      | ########################                  65.0 (Too Acidic)
  Turbidity     | ################################          85.0 (Excessive Turbidity)
  Dissolved O2  | ########################                  63.3 (Low / Polluted)
  Noise Level   | ########################                  65.5 (Exceeds Limit)
                                     ^ Safe limit (50)

====================================================================
              SUGGESTED PREVENTION & CONTROL MEASURES
====================================================================
  [Air Quality - Poor]
   - Shift to public transit, EVs, and renewable power generation.
   - Enforce industrial emission scrubbers and dust control at sites.
  [Water pH - Too Acidic]
   - Neutralize acidic/alkaline industrial effluents before discharge.
   - Monitor chemical runoff and adopt lime/acid dosing treatment.
  [Water Turbidity - High]
   - Use coagulation, sedimentation, and sand filtration before supply.
   - Prevent soil erosion via vegetative buffers along waterways.
  [Dissolved Oxygen - Low]
   - Treat organic sewage in STPs to lower Biochemical Oxygen Demand.
   - Install aerators and stop agricultural fertilizer runoff.
  [Noise Pollution - Exceeds Limit]
   - Enforce no-horn zones, acoustic barriers, and equipment silencers.
   - Restrict high-decibel construction and loudspeakers during night hours.

[Chart Saved] Pollution comparison chart exported to: assignment4_pollution.svg
```

## Generated Chart
![Environmental Pollution Severity Comparison](./assignment4_pollution.svg)

## Conclusion
By normalizing heterogeneous environmental metrics (AQI, pH, NTU, mg/L, and dB) onto a unified severity scale anchored at the permissible limit (`50`), the program objectively identifies the most critical pollutant (`Air (AQI)` at index `107.5` in the sample run), visually highlights threshold exceedances, and delivers actionable pollution-control recommendations for every non-compliant parameter.
