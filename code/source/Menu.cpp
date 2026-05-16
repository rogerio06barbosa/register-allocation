#include "../include/Menu.h"
#include "../include/Parser.h"
#include "../include/RegisterAllocator.h"

#include <filesystem>

using namespace std;

int Menu::runBatchMode(int argc, char* argv[]) {

    if (argc < 5) {
        cerr << "Usage: " << argv[0] << " -b <ranges.txt> <registers.txt> <output.txt>\n";
        return 1;
    }

    string rangesFile = argv[2];
    string registersFile = argv[3];
    outputFile = argv[4];

    if (!checkTXT_Format(rangesFile) || !checkTXT_Format(registersFile) || !checkTXT_Format(outputFile)) {
        cerr << "Error: all file arguments must have a .txt extension.\n";
        return 1;
    }

    try {
        readInputFiles(rangesFile, registersFile, variables, config);
        dataLoaded = true;
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    RegisterAllocator ra;

    ra.loadData(variables, config);
    ra.buildWebs();

    string algo = config.algorithm;

    if (algo == "basic" || algo.empty()) {
        ra.runBasicRegisterAllocation();
    }
    else if (algo == "spilling") {
        ra.runSpillingRegisterAllocation();
    }
    else if (algo == "splitting") {
        ra.runSplittingRegisterAllocation();
    }
    else if (algo == "own") {
        ra.runOwnRegisterAllocation();
    }
    else {
        cerr << "Unknown algorithm: " << algo << "\n";
        return 1;
    }

    ra.writeOutput(outputFile);

    cout << "Batch mode completed. Output: " << outputFile << "\n";

    return 0;
}

void Menu::printSeparator(char c, int width) {
    cout << string(width, c) << "\n";
}

void Menu::printBanner() {
    printSeparator('=');
    cout << "   Register Allocation Tool\n";
    printSeparator('=');
}

void Menu::displayData() {
    if (!dataLoaded || variables.empty()) {
        cout << "  No data loaded.\n";
        return;
    }

    cout << "\n  Loaded " << variables.size() << " variable(s):\n";
    printSeparator('-');

    for (const auto& var : variables) {
        cout << "  Variable: " << var.name << "\n";

        int idx = 0;
        for (const auto& lr : var.liveRanges) {
            cout << "    Range " << idx++ << ": [";

            size_t count = 0;
            for (int lineNum : lr.lines) {
                cout << lineNum;
                count++;
                if (count < lr.lines.size()) cout << ", ";
            }
            cout << "]\n";
        }
    }

    printSeparator('-');
    cout << "  Configuration:\n";
    cout << "    Registers  : " << config.numRegisters << "\n";
    cout << "    Algorithm  : " << (config.algorithm.empty() ? "not set" : config.algorithm);
    if (config.algorithmParam != 0) cout << ", param = " << config.algorithmParam;
    cout << "\n";
    printSeparator('-');
}

void Menu::loadData() {
    cout << "\n  Enter ranges file name (e.g. 'ranges1.txt'): ";
    string ranges_file;
    cin >> ranges_file;

    string path_ranges = "../basic/ranges/" + ranges_file;

    cout << "\n  Enter registers file name (e.g. 'registers1.txt'): ";
    string registers_file;
    cin >> registers_file;

    string path_registers = "../basic/registers/" + registers_file;

    try {
        readInputFiles(path_ranges, path_registers, variables, config);
        dataLoaded = true;
        cout << "  Data loaded successfully\n";
    } catch (const exception& e) {
        cerr << "  Error loading file: " << e.what() << "\n";
        dataLoaded = false;
    }
}

void Menu::setOutputFile() {
    cout << "\n  Enter output file name: ";
    string fileName;
    cin >> fileName;

    if (fileName.length() >= 4 && fileName.substr(fileName.length() - 4) == ".txt") {
        fileName = fileName.substr(0, fileName.length() - 4);
    }

    outputFile = "../basic/output/" + fileName + ".txt";

    filesystem::create_directories("../basic/output/");

    cout << "  Output file set to '" << outputFile << "'.\n";
}

bool Menu::requireData() {
    if (!dataLoaded) {
        cerr << "  Error: load data first (option 1).\n";
        return false;
    }
    return true;
}

void Menu::printMainMenu() {
    cout << "\n";
    printSeparator();
    cout << "   MAIN MENU\n";
    printSeparator();
    cout << "  1. Load Input Files\n";
    cout << "  2. Display Loaded Data\n";
    cout << "  3. Run Register Allocation\n";
    cout << "  4. Set Output File\n";
    cout << "  0. Exit\n";
    printSeparator();
    cout << "  Choice: ";
}

void Menu::runInterfaceMode() {
    printBanner();

    RegisterAllocator ra;

    if (outputFile.empty()) {
        outputFile = "../basic/output/allocation.txt";
        filesystem::create_directories("../basic/output/");
    }

    int choice = -1;

    while (choice != 0) {
        printMainMenu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
        }

        cout << "\n";

        switch (choice) {

            case 1:
                loadData();
                break;

            case 2:
                displayData();
                break;

            case 3:
                if (requireData()) {

                    ra.loadData(variables, config);
                    ra.buildWebs();

                    string algo = config.algorithm;

                    if (algo == "basic" || algo.empty()) {
                        ra.runBasicRegisterAllocation();
                    }
                    else if (algo == "spilling") {
                        ra.runSpillingRegisterAllocation();
                    }
                    else if (algo == "splitting") {
                        ra.runSplittingRegisterAllocation();
                    }
                    else if (algo == "own") {
                        ra.runOwnRegisterAllocation();
                    }
                    else {
                        cerr << "  Unknown algorithm\n";
                        break;
                    }

                    ra.writeOutput(outputFile);
                    cout << "  [Success] Output written to '" << outputFile << "'\n";
                }
                break;

            case 4:
                setOutputFile();
                break;

            case 0:
                cout << "  Goodbye!\n";
                break;

            default:
                cerr << "  Invalid option\n";
        }
    }
}