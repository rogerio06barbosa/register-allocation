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

void Menu::displayVariables() {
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
            if (lr.beginLive) cout << "  (begins here)";
            if (lr.endLive)   cout << "  (ends here)";
            cout << "\n";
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
    cout << "\n  Enter input file name (e.g. ranges1.txt): ";
    string file;
    cin >> file;

    string path = "../basic/ranges/" + file;

    if (!checkTXT_Format(path)) {
        cerr << "  Error: file must have a .txt extension.\n";
        return;
    }

    try {
        readInputFile(path, variables, config);
        inputFile  = path;
        dataLoaded = true;
        cout << "  Data loaded successfully from '" << path << "'.\n";
        displayVariables();
    } catch (const exception& e) {
        cerr << "  Error loading file: " << e.what() << "\n";
        dataLoaded = false;
    }
}

void Menu::setOutputFile() {
    cout << "\n  Enter the output file name (e.g. allocation1): ";
    string fileName;
    cin >> fileName;

    if (fileName.length() >= 4 && fileName.substr(fileName.length() - 4) == ".txt") {
        fileName = fileName.substr(0, fileName.length() - 4);
    }

    outputFile = "../basic/output/" + fileName + ".txt";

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

int Menu::runBatchMode(int argc, char* argv[]) {
    if (argc < 5) {
        cerr << "Usage: " << argv[0] << " -b <ranges.txt> <registers.txt> <allocation.txt>\n";
        return 1;
    }

    string rangesFile    = argv[2];
    string registersFile = argv[3];
    outputFile         = argv[4];

    if (!checkTXT_Format(rangesFile) || !checkTXT_Format(registersFile) || !checkTXT_Format(outputFile)) {
        cerr << "Error: all file arguments must have a .txt extension.\n";
        return 1;
    }

    try {
        readInputFile(rangesFile, variables, config);

        if (config.numRegisters == 0 || config.algorithm.empty()) {
            vector<Variable> dummy;
            readInputFile(registersFile, dummy, config);
        }

        dataLoaded = true;
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    cout << "Batch mode: loaded data from '" << rangesFile << "'.\n";
    displayVariables();

    RegisterAllocator ra;

    if (config.algorithm == "basic" || config.algorithm.empty()) {
        ra.runBasicRegisterAllocation();
    } else if (config.algorithm == "spilling") {
        ra.runSpillingRegisterAllocation();
    } else if (config.algorithm == "splitting") {
        ra.runSplittingRegisterAllocation();
    } else if (config.algorithm == "free") {
        ra.runOwnRegisterAllocation();
    } else {
        cerr << "Warning: unknown algorithm " << config.algorithm << "\n";
    }

    return 0;
}

void Menu::runInterfaceMode() {
    printBanner();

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
                displayVariables();
                break;
            case 3:
                if (requireData()) {
                    config.algorithm = "basic";
                }
                break;
            case 4:
                if (requireData()) {
                    config.algorithm = "spilling";
                    cout << "  Enter max webs to spill (K): ";
                    cin >> config.algorithmParam;
                }
                break;
            case 5:
                if (requireData()) {
                    config.algorithm = "splitting";
                    cout << "  Enter max webs to split (K): ";
                    cin >> config.algorithmParam;
                }
                break;
            case 6:
                if (requireData()) {
                    config.algorithm = "free";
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
}
