# ES-301 Programming Assignments (C++17)

**Student Name:** Rishav Roshan  
**Roll Number:** 0902CS251131  
**Course:** ES-301 / EEES / CSE-B (July–Dec 2026)  
**Assignment Date:** 18.12.2026  
**Submission Deadline:** 25th Dec 2026  
**Faculty:** Dr Namita Saxena  
**Language:** Standard C++17 (no third-party libraries required)

---

## Assignments Overview

Each folder contains the **executable C++17 source code**, a **README** with the **Algorithm**, **Flowchart (Mermaid)**, **Sample Input & Output**, **Generated SVG Chart**, and **Conclusion**.

| # | Module | Title | Source Code | Documentation & Flowchart | Generated Output |
|---|--------|-------|-------------|---------------------------|------------------|
| 1 | Module 1 – Introduction to Energy Science | Renewable Energy Consumption and Efficiency Analysis | [`assignment1.cpp`](./assignment1_renewable_energy/assignment1.cpp) | [README](./assignment1_renewable_energy/README.md) | [SVG Chart](./assignment1_renewable_energy/assignment1_chart.svg) |
| 2 | Module 2 – Ecosystems | Ecosystem Analysis – Food Chain and Energy Flow | [`assignment2.cpp`](./assignment2_ecosystem_energy_flow/assignment2.cpp) | [README](./assignment2_ecosystem_energy_flow/README.md) | [SVG Chart](./assignment2_ecosystem_energy_flow/assignment2_energy_flow.svg) |
| 3 | Module 3 – Biodiversity and Its Conservation | Biodiversity Assessment and Conservation Analysis | [`assignment3.cpp`](./assignment3_biodiversity/assignment3.cpp) | [README](./assignment3_biodiversity/README.md) | [SVG Chart](./assignment3_biodiversity/assignment3_biodiversity.svg) / [CSV](./assignment3_biodiversity/assignment3_biodiversity.csv) |
| 4 | Module 4 – Environmental Pollution | Environmental Pollution Monitoring and Analysis | [`assignment4.cpp`](./assignment4_pollution_monitoring/assignment4.cpp) | [README](./assignment4_pollution_monitoring/README.md) | [SVG Chart](./assignment4_pollution_monitoring/assignment4_pollution.svg) |
| 5 | Module 5 – Social Issues and the Environment | Rainwater Harvesting and Water Conservation Calculator | [`assignment5.cpp`](./assignment5_rainwater_harvesting/assignment5.cpp) | [README](./assignment5_rainwater_harvesting/README.md) | [SVG Chart](./assignment5_rainwater_harvesting/assignment5_rainwater.svg) |

---

## Repository Structure

```text
es301-cpp-assignments/
├── Makefile
├── .gitignore
├── README.md
├── assignment1_renewable_energy/
│   ├── assignment1.cpp
│   ├── assignment1_chart.svg
│   └── README.md
├── assignment2_ecosystem_energy_flow/
│   ├── assignment2.cpp
│   ├── assignment2_energy_flow.svg
│   └── README.md
├── assignment3_biodiversity/
│   ├── assignment3.cpp
│   ├── assignment3_biodiversity.csv
│   ├── assignment3_biodiversity.svg
│   └── README.md
├── assignment4_pollution_monitoring/
│   ├── assignment4.cpp
│   ├── assignment4_pollution.svg
│   └── README.md
└── assignment5_rainwater_harvesting/
    ├── assignment5.cpp
    ├── assignment5_rainwater.svg
    └── README.md
```

---

## Build and Run Instructions

### Prerequisites
- Any C++17 compiler (e.g., `g++` 7+ or `clang++` 5+)
- Optional: `make`

### Compile All Assignments Using Make
```bash
make all
```

### Compile Individually
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 assignment1_renewable_energy/assignment1.cpp -o assignment1_renewable_energy/assignment1
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 assignment2_ecosystem_energy_flow/assignment2.cpp -o assignment2_ecosystem_energy_flow/assignment2
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 assignment3_biodiversity/assignment3.cpp -o assignment3_biodiversity/assignment3
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 assignment4_pollution_monitoring/assignment4.cpp -o assignment4_pollution_monitoring/assignment4
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 assignment5_rainwater_harvesting/assignment5.cpp -o assignment5_rainwater_harvesting/assignment5
```

### Run Any Program
```bash
./assignment1_renewable_energy/assignment1
./assignment2_ecosystem_energy_flow/assignment2
./assignment3_biodiversity/assignment3
./assignment4_pollution_monitoring/assignment4
./assignment5_rainwater_harvesting/assignment5
```

> Each program generates both **terminal ASCII visualizations** and a standalone **SVG chart** (plus a CSV export in Assignment 3) in the current working directory using only standard C++17—no Python or external plotting libraries needed.
