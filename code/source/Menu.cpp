//
// Created by roger on 15/05/2026.
//

#include "../include/Menu.h"
#include "../include/Parser.h"
#include "../include/RegisterAllocator.h"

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
            cout << "]";

            cout << "\n";
        }
    }

    printSeparator('-');
    cout << "  Configuration:\n";
    cout << "    Registers  : " << config.numRegisters << "\n";
    cout << "    Algorithm  : " << (config.algorithm.empty() ? "not set" : config.algorithm);
    if (config.algorithmParam != 0) cout << ", k = " << config.algorithmParam;
    cout << "\n";
    printSeparator('-');
}

void Menu::loadData() {
    cout << "\n  Enter ranges path name '<algo>/ranges<n>.txt' (e.g. 'basic/ranges2.txt' or 'splitting/ranges1.txt'): ";
    string input_path;
    cin >> input_path;
    string path_ranges;
    size_t pos = input_path.find('/');
    string algo;

    if (pos != string::npos) {
        algo = input_path.substr(0, pos);
        string filename = input_path.substr(pos + 1);
        path_ranges = "../" + algo + "/ranges/" + filename;
    } else {
        cout << "  [Warning] Format without path detected. Execute 'basic' algorithm by default.\n";
        path_ranges = "../basic/ranges/" + input_path;
    }

    if (!checkTXT_Format(path_ranges)) {
        cerr << "  Error: file must have a .txt extension.\n";
        return;
    }

    cout << "\n  Enter registers file name (e.g. 'registers1.txt'): ";
    string registers_file;
    cin >> registers_file;
    string path_registers = "../" + algo + "/registers/" + registers_file;

    if (!checkTXT_Format(path_registers)) {
        cerr << "  Error: file must have a .txt extension.\n";
        return;
    }

    try {
        readInputFiles(path_ranges, path_registers, variables, config);
        inputRangesFile = path_ranges;
        inputRegistersFile = path_registers;
        dataLoaded = true;
        cout << "  Data loaded successfully\n";
    } catch (const exception& e) {
        cerr << "  Error loading file: " << e.what() << "\n";
        dataLoaded = false;
    }
}

void Menu::setOutputFile() {
    cout << "\n  Enter the output file name (e.g. 'allocation1.txt'): ";
    string fileName;
    cin >> fileName;

    if (fileName.length() >= 4 && fileName.substr(fileName.length() - 4) == ".txt") {
        fileName = fileName.substr(0, fileName.length() - 4);
    }

    outputFile = fileName + ".txt";

    cout << "  Output file safely set to '" << outputFile << "'.\n";
}

bool Menu::requireData() {
    if (!dataLoaded) {
        cerr << "  Error: no data loaded. Please load an input file first (option 1).\n";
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
    cout << "  2. Display Loaded Data & Active Configuration\n";
    cout << "  3. Run Register Allocation\n";
    cout << "  4. Set Output File\n";
    cout << "  0. Exit\n";
    printSeparator();
    cout << "  Choice: ";
}

int Menu::runBatchMode(int argc, char* argv[]) {
    if (argc < 5) {
        cerr << "Usage: " << argv[0] << " -b <ranges.txt> <registers.txt> <allocation.txt>\n";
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

    cout << "Batch mode: loaded data from '" << rangesFile << "'.\n";
    displayData();

    RegisterAllocator ra;

    ra.loadData(variables, config);
    ra.buildWebs();

    string finalOutput;

    if (config.algorithm == "basic" || config.algorithm.empty()) {
        finalOutput = "basic/output/" + outputFile;
        ra.runBasicRegisterAllocation();
    } else if (config.algorithm == "spilling") {
        finalOutput = "spilling/output/" + outputFile;
        ra.runSpillingRegisterAllocation();
    } else if (config.algorithm == "splitting") {
        finalOutput = "splitting/output/" + outputFile;
        ra.runSplittingRegisterAllocation();
    } else if (config.algorithm == "free") {
        finalOutput = "free/output/" + outputFile;
        ra.runFreeRegisterAllocation();
    } else {
        cerr << "Warning: unknown algorithm " << config.algorithm << "\n";
    }

    ra.writeOutput(finalOutput);
    cout << "Batch mode: Results safely exported to '" << finalOutput << "'\n";

    return 0;
}

void Menu::runInterfaceMode() {
    printBanner();

    RegisterAllocator ra;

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
            case 0:
                cout << "  Goodbye!\n";
                break;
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

                    cout << "  [System] Detecting algorithm from config: '" << algo << "'\n";

                    string baseFileName = outputFile.empty() ? "allocation.txt" : outputFile;
                    string finalOutput;

                    if (algo == "basic" || algo.empty()) {
                        finalOutput = "../basic/output/" + baseFileName;
                        cout << "   [Basic] Running Basic Register Allocation...\n";
                        ra.runBasicRegisterAllocation();
                    }
                    else if (algo == "spilling") {
                        finalOutput = "../spilling/output/" + baseFileName;
                        cout << "   [Spilling] Running Register Allocation with Spilling (K=" << config.algorithmParam << ")...\n";
                        ra.runSpillingRegisterAllocation();
                    }
                    else if (algo == "splitting") {
                        finalOutput = "../splitting/output/" + baseFileName;
                        cout << "   [Splitting] Running Register Allocation with Splitting (K=" << config.algorithmParam << ")...\n";
                        ra.runSplittingRegisterAllocation();
                    }
                    else if (algo == "free") {
                        finalOutput = "../free/output/" + baseFileName;
                        cout << "   [Free] Running Free Register Allocation...\n";
                        ra.runFreeRegisterAllocation();
                    }
                    else {
                        cerr << "  [Error] Unknown algorithm variant in config: " << algo << "\n";
                        break;
                    }

                    ra.writeOutput(finalOutput);
                    cout << "  [Success] Results safely exported to '" << finalOutput << endl;
                }
                break;
            case 4:
                setOutputFile();
                break;
            default:
                cerr << "  Invalid option. Please enter a number between 0 and 4.\n";
                break;
        }
    }
}
