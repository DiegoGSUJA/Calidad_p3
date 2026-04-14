/**
 * @file test_main.cpp
 * @brief Unit tests for the emergency simulation logic using Google Test.
 */

#include <gtest/gtest.h>
#include <iostream>
#include <sstream>
#include <vector>
#include "../src/core_logic.h"

/**
 * @brief Test suite for the simulation logic.
 * Demonstrates the use of stringstream to validate console output. [cite: 197, 229]
 */
class SimulationTest : public ::testing::Test {
protected:
    std::streambuf* orig_buf;
    std::stringstream test_out;

    void SetUp() override {
        // Redirect cout to our stringstream 
        orig_buf = std::cout.rdbuf(test_out.rdbuf());
    }

    void TearDown() override {
        // Restore original cout
        std::cout.rdbuf(orig_buf);
    }
};

/**
 * @brief Happy Path Test: Valid execution for a known city (SEVILLA). [cite: 193, 194]
 */
TEST_F(SimulationTest, RunSimulation_ViewPioneers_HappyPath) {
    // Setup: We assume CSVs are available or MediExpress is mocked/initialized
    std::vector<std::string> empty_cifs;
    MediExpress medi("pa_medicamentos.csv", "laboratorios.csv", "farmacias.csv", empty_cifs);

    simularGestionEmergencia(medi, "SEVILLA");

    std::string output = test_out.str();
    
    // Verify mandatory protocol messages [cite: 237]
    EXPECT_NE(output.find("--- STARTING EMERGENCY PROTOCOL IN SEVILLA ---"), std::string::npos);
    EXPECT_NE(output.find("Protocol closed correctly."), std::string::npos);
    
    // Check if reinforcement logic was triggered if stock was low
    // (Actual verification depends on the CSV data state)
}

/**
 * @brief Edge Case: Execution with a city that has no registered pharmacies. [cite: 193, 194]
 */
TEST_F(SimulationTest, RunSimulation_ImmediateExit_EdgeCase) {
    std::vector<std::string> empty_cifs;
    MediExpress medi("pa_medicamentos.csv", "laboratorios.csv", "farmacias.csv", empty_cifs);

    // City with no data
    simularGestionEmergencia(medi, "NON_EXISTENT_CITY");

    std::string output = test_out.str();
    
    // Verify the specific branch for no pharmacies is reached [cite: 237]
    EXPECT_NE(output.find("No pharmacies registered in this zone for emergency"), std::string::npos);
    EXPECT_NE(output.find("Protocol closed correctly."), std::string::npos);
}

/**
 * @brief Error Case: Verify behavior with invalid/empty input to prevent crashes. [cite: 193, 195]
 */
TEST_F(SimulationTest, RunSimulation_InvalidChoice_ErrorHandling) {
    std::vector<std::string> empty_cifs;
    MediExpress medi("pa_medicamentos.csv", "laboratorios.csv", "farmacias.csv", empty_cifs);

    // Testing with an empty string as city name
    simularGestionEmergencia(medi, "");

    std::string output = test_out.str();
    
    // The system should handle empty strings gracefully without crashing [cite: 195]
    EXPECT_NE(output.find("--- STARTING EMERGENCY PROTOCOL IN  ---"), std::string::npos);
    EXPECT_NE(output.find("Protocol closed correctly."), std::string::npos);
}