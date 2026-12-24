# Programming Assignment 3: Biodiversity Assessment and Conservation Analysis

**Student Name:** Rishav Roshan | **Roll No.:** 0902CS251131  
**Module 3:** Biodiversity and Its Conservation  
**Course:** ES-301 / EEES / CSE-B (July–Dec 2026)  
**Source File:** [`assignment3.cpp`](./assignment3.cpp)

## Objective
To develop a C++ biodiversity monitoring system to record, classify, analyze, and generate conservation recommendations for plant and animal species in a local ecosystem.

## Problem Statement
Maintain a dataset of plant and animal species with their population counts and categories (**Common, Endangered, Endemic**). Compute total species count, total population, lowest-population species, percentage of endangered species, and suggest appropriate conservation measures based on the recorded data.

## Algorithm
1. **Start**.
2. Ask the user to select input mode:
   - Option 1: Load built-in local ecosystem dataset (10 plant and animal species).
   - Option 2: Enter a custom species dataset.
   - Option 3: Load built-in dataset and append custom species.
3. For each species entered manually, validate name, type (`Plant`/`Animal`), category (`Common`/`Endangered`/`Endemic`), and population (`> 0`).
4. Traverse the dataset to compute:
   - `totalSpecies`, `plantCount`, `animalCount`
   - `totalPopulation`
   - Category counts (`commonCount`, `endemicCount`, `endangeredCount`)
   - `minPop` (lowest individual population)
5. Compute category percentages (`count / totalSpecies * 100`) and the Shannon–Wiener diversity index: `H' = -sum(p_i * ln(p_i))`.
6. Display the formatted Biodiversity Database table, population analysis summary, and all species sharing `minPop`.
7. Display an ASCII population bar chart with distinct category tags (`[COM]`, `[EDM]`, `[END]`).
8. Generate dynamic conservation recommendations based on the percentage of endangered species, presence of endemic species, and critically low population counts (`< 25`).
9. Export the dataset to `assignment3_biodiversity.csv` and the visual chart to `assignment3_biodiversity.svg`.
10. **Stop**.

## Flowchart

```mermaid
flowchart TD
    A([Start]) --> B["Select Input Mode<br/>(1: Built-in, 2: Custom, 3: Built-in + Add)"]
    B --> C["Load / Input Species Records<br/>(Name, Type, Category, Population > 0)"]
    C --> D["Traverse Dataset:<br/>Sum Population, Count Plants/Animals,<br/>Count Common/Endemic/Endangered, Find Min Pop"]
    D --> E["Calculate Category Percentages &<br/>Shannon-Wiener Diversity Index (H')"]
    E --> F["Display Biodiversity Database &<br/>Population Analysis Report"]
    F --> G["Render ASCII Population Bar Chart"]
    G --> H{"Endangered % >= 25%?"}
    H -- Yes --> I["Output CRITICAL Alert &<br/>Urgent Protection Measures"]
    H -- No --> J["Output MODERATE/LOW Alert &<br/>Monitoring Measures"]
    I --> K["Add Endemic & Low-Population<br/>Recommendations if applicable"]
    J --> K
    K --> L["Export CSV & SVG Chart"]
    L --> M([End])
```

## Compile and Run
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 assignment3.cpp -o assignment3
./assignment3
```

## Sample Input
```text
Enter choice (1-3): 1
```
*(Selects the built-in 10-species local ecosystem dataset; modes 2 and 3 allow entering custom species interactively.)*

## Sample Output
```text
====================================================================
                       BIODIVERSITY DATABASE
====================================================================
#   Species Name              Type      Category       Population
------------------------------------------------------------------
1   Neem Tree                 Plant     Common                 450
2   Banyan Tree               Plant     Common                 120
3   Malabar Gliding Frog      Animal    Endemic                 38
4   Bengal Tiger              Animal    Endangered              14
5   Indian Giant Squirrel     Animal    Endemic                 62
6   Rauvolfia Serpentina      Plant     Endangered              27
7   Spotted Deer              Animal    Common                 310
8   Nilgiri Tahr              Animal    Endangered              19
9   Teak Tree                 Plant     Common                 280
10  Malabar Lily              Plant     Endemic                 45
------------------------------------------------------------------

====================================================================
                   SPECIES POPULATION ANALYSIS
====================================================================
  Total Number of Species  : 10 (Plants: 5, Animals: 5)
  Total Population         : 1365 individuals
  Common Species           : 4 (40.00%)
  Endemic Species          : 3 (30.00%)
  Endangered Species       : 3 (30.00%)
  Shannon-Wiener Index (H'): 1.78
  Lowest Population Species: Bengal Tiger (14 individuals, Endangered)

--- Population Bar Chart ---
  Neem Tree               | ################################ 450 [COM]
  Banyan Tree             | ######### 120 [COM]
  Malabar Gliding Frog    | ### 38 [EDM]
  Bengal Tiger            | # 14 [END]
  Indian Giant Squirrel   | #### 62 [EDM]
  Rauvolfia Serpentina    | ## 27 [END]
  Spotted Deer            | ###################### 310 [COM]
  Nilgiri Tahr            | # 19 [END]
  Teak Tree               | #################### 280 [COM]
  Malabar Lily            | ### 45 [EDM]
  Legend: [COM] Common, [EDM] Endemic, [END] Endangered

====================================================================
                      CONSERVATION REPORT
====================================================================
  ALERT LEVEL: CRITICAL (30.00% of species are endangered)
  - Establish strict protected habitats / wildlife sanctuaries immediately.
  - Launch captive breeding, seed-bank storage, and anti-poaching patrols.
  - Protect native microhabitats for 3 endemic species (found uniquely in this region).
  - Prevent invasive species introduction and habitat fragmentation.
  - Immediate genetic & population recovery plan required for species below 25 individuals.
  - Promote community awareness, eco-tourism controls, and biodiversity registers.

[CSV Saved]   Database exported to : assignment3_biodiversity.csv
[Chart Saved] Chart exported to    : assignment3_biodiversity.svg
```

## Generated Files & Chart
- CSV database export: [`assignment3_biodiversity.csv`](./assignment3_biodiversity.csv)
- Chart:

![Biodiversity Population and Conservation Status](./assignment3_biodiversity.svg)

## Conclusion
The biodiversity monitoring system successfully stores and classifies plant and animal species, quantifies ecosystem health using population counts, endangered percentage, and the Shannon–Wiener index (`H' = 1.78`), identifies vulnerable species (`Bengal Tiger` with 14 individuals), and produces targeted conservation measures alongside reusable CSV and SVG exports.
