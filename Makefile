CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2

.PHONY: all clean

TARGETS := \
	assignment1_renewable_energy/assignment1 \
	assignment2_ecosystem_energy_flow/assignment2 \
	assignment3_biodiversity/assignment3 \
	assignment4_pollution_monitoring/assignment4 \
	assignment5_rainwater_harvesting/assignment5

all: $(TARGETS)

assignment1_renewable_energy/assignment1: assignment1_renewable_energy/assignment1.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

assignment2_ecosystem_energy_flow/assignment2: assignment2_ecosystem_energy_flow/assignment2.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

assignment3_biodiversity/assignment3: assignment3_biodiversity/assignment3.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

assignment4_pollution_monitoring/assignment4: assignment4_pollution_monitoring/assignment4.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

assignment5_rainwater_harvesting/assignment5: assignment5_rainwater_harvesting/assignment5.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f $(TARGETS)
