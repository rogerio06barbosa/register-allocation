//
// Created by roger on 15/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_MENU_H
#define DA2026_PRJ2_T07_G01_MENU_H

/**
 * @file Menu.h
 * @brief Entry point for the Register Allocation Tool.
 *
 * Supports two modes:
 *  - Interactive menu mode (default)
 *  - Batch mode: ./Program -b ranges.txt registers.txt allocation.txt
 *
 * The menu exposes all register allocation functionalities:
 *  1. Load input data
 *  2. Display loaded variables and live ranges
 *  3. Basic register allocation
 *  4. Register allocation with web spilling
 *  5. Register allocation with web splitting
 *  6. Custom (free) register allocation
 *  0. Exit
 */

#include <vector>

#include "RegisterAllocator.h"

using namespace std;

/**
 * @brief Provides the interactive and batch-mode interface for the register allocation tool.
 */
class Menu {
    std::vector<Variable> variables;
    CompilerConfig config;
    std::string inputRangesFile;
    std::string inputRegistersFile;
    std::string outputFile;
    bool dataLoaded = false;

    /** * @brief Prints a formatted section separator.
     * @param c The character to use for the separator.
     * @param width The number of characters to print.
     */
    void printSeparator(char c = '-', int width = 60);

    /** @brief Prints the tool banner. */
    void printBanner();

    /** @brief Prints the variable list with their live ranges and the current Allocation Configuration. */
    void displayData();

    /** @brief Prompts user for an input file paths, loads and parses them. */
    void loadData();

    /** @brief Prompts user for an output file path and stores it globally. */
    void setOutputFile();

    /** * @brief Checks that data has been loaded before running an algorithm.
     * @return True if data is successfully loaded, false otherwise.
     */
    bool requireData();

    /** @brief Prints the main interactive menu options. */
    void printMainMenu();

public:
    /**
     * @brief Runs the tool in batch mode.
     *
     * Expected argument order: -b ranges.txt registers.txt allocation.txt
     * The ranges.txt file is expected to contain both live ranges AND the configuration
     * block (registers + algorithm), as described in the project specification.
     *
     * @param argc Argument count from main.
     * @param argv Argument values from main.
     * @return 0 on success, 1 on error.
     */
    int runBatchMode(int argc, char* argv[]);

    /**
     * @brief Runs the tool in interactive interface mode.
     * * Displays a menu-driven terminal interface allowing the user to load files,
     * view data, select algorithms, and specify output paths dynamically.
     */
    void runInterfaceMode();
};

#endif //DA2026_PRJ2_T07_G01_MENU_H