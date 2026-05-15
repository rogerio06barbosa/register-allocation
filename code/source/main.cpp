/**
 * @file main.cpp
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

#include "../include/Parser.h"
#include "../include/RegisterAllocator.h"

#include <iostream>
#include <string>
#include <stdexcept>
#include <iomanip>

using namespace std;

void runBasicRegisterAllocation();
void runSpillingRegisterAllocation();
void runSplittingRegisterAllocation();
void runOwnRegisterAllocation();

static vector<Variable> g_variables;
static ProgramConfig    g_config;
static bool             g_dataLoaded = false;
static string           g_inputFile;
static string           g_outputFile;

/** @brief Prints a formatted section separator. */
static void printSeparator(char c = '-', int width = 60) {
    cout << string(width, c) << "\n";
}

/** @brief Prints the tool banner. */
static void printBanner() {
    printSeparator('=');
    cout << "   Register Allocation Tool  |  DA 2026 – PRJ2 T07 G01\n";
    printSeparator('=');
}

/** @brief Prints the variable list with their live ranges in a human-readable form. */
static void displayVariables() {
    if (!g_dataLoaded || g_variables.empty()) {
        cout << "  No data loaded.\n";
        return;
    }

    cout << "\n  Loaded " << g_variables.size() << " variable(s):\n";
    printSeparator('-');

    for (const auto& var : g_variables) {
        cout << "  Variable: " << var.name << "\n";
        int idx = 0;
        for (const auto& lr : var.liveRanges) {
            cout << "    Range " << idx++ << ": [";
            for (size_t i = 0; i < lr.lines.size(); i++) {
                cout << lr.lines[i];
                if (i + 1 < lr.lines.size()) cout << ", ";
            }
            cout << "]";
            if (lr.beginLive) cout << "  (begins here)";
            if (lr.endLive)   cout << "  (ends here)";
            cout << "\n";
        }
    }

    printSeparator('-');
    cout << "  Configuration:\n";
    cout << "    Registers  : " << g_config.numRegisters << "\n";
    cout << "    Algorithm  : " << (g_config.algorithm.empty() ? "not set" : g_config.algorithm);
    if (g_config.algorithmParam != 0) cout << ", param = " << g_config.algorithmParam;
    cout << "\n";
    printSeparator('-');
}

/** @brief Prompts user for an input file path, loads and parses it. */
static void loadData() {
    cout << "\n  Enter input file path (e.g. data/ranges.txt): ";
    string path;
    cin >> path;

    if (!checkTXT_Format(path)) {
        cerr << "  Error: file must have a .txt extension.\n";
        return;
    }

    try {
        readInputFile(path, g_variables, g_config);
        g_inputFile  = path;
        g_dataLoaded = true;
        cout << "  Data loaded successfully from '" << path << "'.\n";
        displayVariables();
    } catch (const exception& e) {
        cerr << "  Error loading file: " << e.what() << "\n";
        g_dataLoaded = false;
    }
}

/** @brief Prompts user for an output file path and stores it globally. */
static void setOutputFile() {
    cout << "\n  Enter output file path (e.g. output/allocation.txt): ";
    string path;
    cin >> path;
    g_outputFile = path;
    cout << "  Output file set to '" << g_outputFile << "'.\n";
}

/** @brief Checks that data has been loaded before running an algorithm. */
static bool requireData() {
    if (!g_dataLoaded) {
        cerr << "  Error: no data loaded. Please load an input file first (option 1).\n";
        return false;
    }
    return true;
}

static void printMenu() {
    cout << "\n";
    printSeparator();
    cout << "  MAIN MENU\n";
    printSeparator();
    cout << "  1. Load input file\n";
    cout << "  2. Display loaded variables & configuration\n";
    cout << "  3. Basic register allocation\n";
    cout << "  4. Register allocation with web spilling\n";
    cout << "  5. Register allocation with web splitting\n";
    cout << "  6. Custom (free) register allocation\n";
    cout << "  7. Set output file\n";
    cout << "  0. Exit\n";
    printSeparator();
    cout << "  Choice: ";
}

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
static int runBatchMode(int argc, char* argv[]) {
    if (argc < 5) {
        cerr << "Usage: " << argv[0] << " -b <ranges.txt> <registers.txt> <allocation.txt>\n";
        return 1;
    }

    string rangesFile    = argv[2];
    string registersFile = argv[3];
    g_outputFile         = argv[4];

    if (!checkTXT_Format(rangesFile) || !checkTXT_Format(registersFile) || !checkTXT_Format(g_outputFile)) {
        cerr << "Error: all file arguments must have a .txt extension.\n";
        return 1;
    }

    try {
        readInputFile(rangesFile, g_variables, g_config);

        if (g_config.numRegisters == 0 || g_config.algorithm.empty()) {
            vector<Variable> dummy;
            readInputFile(registersFile, dummy, g_config);
        }

        g_dataLoaded = true;
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    cout << "Batch mode: loaded data from '" << rangesFile << "'.\n";
    displayVariables();

    if (g_config.algorithm == "basic" || g_config.algorithm.empty()) {
        runBasicRegisterAllocation();
    } else if (g_config.algorithm == "spilling") {
        runSpillingRegisterAllocation();
    } else if (g_config.algorithm == "splitting") {
        runSplittingRegisterAllocation();
    } else if (g_config.algorithm == "free") {
        runOwnRegisterAllocation();
    } else {
        cerr << "Warning: unknown algorithm '" << g_config.algorithm << "'. Running basic.\n";
        runBasicRegisterAllocation();
    }

    return 0;
}

int main(int argc, char* argv[]) {
    if (argc >= 2 && string(argv[1]) == "-b") {
        return runBatchMode(argc, argv);
    }

    printBanner();

    int choice = -1;
    while (choice != 0) {
        printMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
        }

        cout << "\n";

        switch (choice) {
            case 0:
                cout << "  Goodbye!\n";
                break;

            case 1:
                loadData();
                break;

            case 2:
                displayVariables();
                break;

            case 3:
                if (requireData()) {
                    g_config.algorithm = "basic";
                    runBasicRegisterAllocation();
                }
                break;

            case 4:
                if (requireData()) {
                    g_config.algorithm = "spilling";
                    if (g_config.algorithmParam == 0) {
                        cout << "  Enter max webs to spill (K): ";
                        cin >> g_config.algorithmParam;
                    }
                    runSpillingRegisterAllocation();
                }
                break;

            case 5:
                if (requireData()) {
                    g_config.algorithm = "splitting";
                    if (g_config.algorithmParam == 0) {
                        cout << "  Enter max webs to split (K): ";
                        cin >> g_config.algorithmParam;
                    }
                    runSplittingRegisterAllocation();
                }
                break;

            case 6:
                if (requireData()) {
                    g_config.algorithm = "free";
                    runOwnRegisterAllocation();
                }
                break;

            case 7:
                setOutputFile();
                break;

            default:
                cerr << "  Invalid option. Please enter a number between 0 and 7.\n";
                break;
        }
    }

    return 0;
}