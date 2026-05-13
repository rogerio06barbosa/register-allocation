#include "Menu.h"
#include "Parser.h"
#include "RegisterAllocator.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <limits>
#include <memory>
#include <filesystem>
#include <algorithm>
#include <vector>
#include <string>

namespace fs = std::filesystem;

// ─── ANSI colours ─────────────────────────────────────────────────────────────
static const std::string RESET  = "\033[0m";
static const std::string BOLD   = "\033[1m";
static const std::string CYAN   = "\033[36m";
static const std::string GREEN  = "\033[32m";
static const std::string YELLOW = "\033[33m";
static const std::string RED    = "\033[31m";
static const std::string DIM    = "\033[2m";

// ─── Banner ───────────────────────────────────────────────────────────────────
static void printBanner() {
    std::cout << BOLD << CYAN;
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════════════╗\n";
    std::cout << "  ║     Compiler Register Allocation Tool  v1.0      ║\n";
    std::cout << "  ║     DA Project II — Spring 2026                  ║\n";
    std::cout << "  ╚══════════════════════════════════════════════════╝\n";
    std::cout << RESET << "\n";
}

static void printMenuLine(const std::string &key, const std::string &desc) {
    std::cout << "  " << BOLD << CYAN << "[" << key << "]" << RESET
              << "  " << desc << "\n";
}

// ─── Collect .txt files from a folder, sorted ────────────────────────────────
static std::vector<std::string> collectTxtFiles(const std::string &dir) {
    std::vector<std::string> files;
    if (!fs::exists(dir) || !fs::is_directory(dir)) return files;
    for (auto &entry : fs::directory_iterator(dir)) {
        if (entry.is_regular_file() && entry.path().extension() == ".txt")
            files.push_back(entry.path().string());
    }
    std::sort(files.begin(), files.end());
    return files;
}

/**
 * @brief Shows a numbered list of .txt files from `dir` and lets the user
 *        pick one by number. Returns the chosen path, or "" on cancel.
 */
static std::string pickFile(const std::string &label, const std::string &dir) {
    auto files = collectTxtFiles(dir);

    std::cout << "\n  " << BOLD << label << RESET << "\n";

    if (files.empty()) {
        std::cout << DIM << "  (no .txt files found in '" << dir << "')\n" << RESET;
        std::cout << YELLOW << "  Enter path manually: " << RESET;
        std::string manual;
        std::getline(std::cin, manual);
        return manual;
    }

    for (size_t i = 0; i < files.size(); ++i) {
        std::string fname = fs::path(files[i]).filename().string();
        std::cout << "  " << BOLD << CYAN << "[" << (i + 1) << "]" << RESET
                  << "  " << fname << "\n";
    }
    std::cout << "  " << BOLD << CYAN << "[0]" << RESET << "  Enter path manually\n";

    while (true) {
        std::cout << YELLOW << "  Choice: " << RESET;
        std::string input;
        std::getline(std::cin, input);
        try {
            int choice = std::stoi(input);
            if (choice == 0) {
                std::cout << YELLOW << "  Path: " << RESET;
                std::string manual;
                std::getline(std::cin, manual);
                return manual;
            }
            if (choice >= 1 && choice <= (int)files.size())
                return files[choice - 1];
        } catch (...) {}
        std::cout << RED << "  Invalid choice, try again.\n" << RESET;
    }
}

// ─── Session state ────────────────────────────────────────────────────────────
struct Session {
    std::string rangesFile;
    std::string registersFile;
    std::string outputFile;

    std::vector<Web>   webs;
    RegisterConfig     config{};
    bool filesLoaded  = false;
    bool graphBuilt   = false;
    bool allocated    = false;

    std::unique_ptr<RegisterAllocator> allocator;
    AllocationResult                   result{};
};

// ─── Action: load files ───────────────────────────────────────────────────────
static void actionLoad(Session &s) {
    std::cout << "\n" << BOLD << "  ── Load Input Files ──" << RESET << "\n";

    // Ranges file
    s.rangesFile = pickFile("Select Ranges file:", "data/ranges");
    if (s.rangesFile.empty()) { std::cout << RED << "  Cancelled.\n" << RESET; return; }

    // Registers file
    s.registersFile = pickFile("Select Registers file:", "data/registers");
    if (s.registersFile.empty()) { std::cout << RED << "  Cancelled.\n" << RESET; return; }

    // Output file name
    std::cout << "\n  " << BOLD << "Output file name" << RESET << "\n";
    std::cout << YELLOW << "  Enter output filename (e.g. allocation1.txt): " << RESET;
    std::getline(std::cin, s.outputFile);
    if (s.outputFile.empty()) s.outputFile = "allocation_out.txt";

    try {
        s.webs   = parseRanges(s.rangesFile);
        s.config = parseRegisters(s.registersFile);
        s.filesLoaded = true;
        s.graphBuilt  = false;
        s.allocated   = false;
        s.allocator.reset();

        std::cout << GREEN << "\n  ✔ Loaded " << s.webs.size() << " web(s) from '"
                  << fs::path(s.rangesFile).filename().string() << "'\n";
        std::cout << "  ✔ Registers: " << s.config.numRegisters
                  << "  Algorithm: " << s.config.algorithm;
        if (s.config.algorithmParam > 0)
            std::cout << " (" << s.config.algorithmParam << ")";
        std::cout << RESET << "\n";
    } catch (const std::exception &e) {
        std::cout << RED << "\n  ✘ Error: " << e.what() << RESET << "\n";
        s.filesLoaded = false;
    }
}

// ─── Action: show webs ────────────────────────────────────────────────────────
static void actionShowWebs(const Session &s) {
    if (!s.filesLoaded) { std::cout << RED << "  ✘ Load files first.\n" << RESET; return; }
    std::cout << "\n" << BOLD << "  ── Live Webs ──" << RESET << "\n";
    for (auto &w : s.webs) {
        std::cout << "  web" << std::setw(3) << w.getId()
                  << "  [" << std::setw(6) << w.getVarName() << "]  "
                  << w.toString() << "\n";
    }
    std::cout << "  Total: " << s.webs.size() << " web(s)\n";
}

// ─── Action: build graph ──────────────────────────────────────────────────────
static void actionBuildGraph(Session &s) {
    if (!s.filesLoaded) { std::cout << RED << "  ✘ Load files first.\n" << RESET; return; }
    s.allocator = std::make_unique<RegisterAllocator>(s.webs, s.config);
    s.allocator->buildInterferenceGraph();
    s.graphBuilt = true;
    s.allocated  = false;
    std::cout << GREEN << "  ✔ Interference graph built.\n" << RESET;
    s.allocator->printGraph();
}

// ─── Action: run allocation ───────────────────────────────────────────────────
static void actionAllocate(Session &s) {
    if (!s.filesLoaded) { std::cout << RED << "  ✘ Load files first.\n" << RESET; return; }
    if (!s.graphBuilt) {
        s.allocator = std::make_unique<RegisterAllocator>(s.webs, s.config);
        s.allocator->buildInterferenceGraph();
        s.graphBuilt = true;
    }
    s.result    = s.allocator->allocate();
    s.allocated = true;
    s.allocator->printResult(s.result);

    if (!s.result.feasible)
        std::cerr << RED << "  WARNING: Allocation infeasible with "
                  << s.config.numRegisters << " register(s).\n" << RESET;
}

// ─── Action: save output ──────────────────────────────────────────────────────
static void actionSave(Session &s) {
    if (!s.allocated) { std::cout << RED << "  ✘ Run allocation first.\n" << RESET; return; }
    try {
        s.allocator->writeOutput(s.result, s.outputFile);
        std::cout << GREEN << "  ✔ Output saved to '" << s.outputFile << "'\n" << RESET;
    } catch (const std::exception &e) {
        std::cout << RED << "  ✘ " << e.what() << RESET << "\n";
    }
}

// ─── Action: run all ─────────────────────────────────────────────────────────
static void actionRunAll(Session &s) {
    actionLoad(s);
    if (!s.filesLoaded) return;
    actionBuildGraph(s);
    actionAllocate(s);
    actionSave(s);
}

// ─── Interactive menu ─────────────────────────────────────────────────────────
void runInteractiveMenu() {
    printBanner();
    Session s;

    while (true) {
        std::cout << "\n" << BOLD << "  ── Main Menu ──" << RESET << "\n";
        printMenuLine("1", "Load input files");
        printMenuLine("2", "Show parsed webs");
        printMenuLine("3", "Build & display interference graph");
        printMenuLine("4", "Run register allocation");
        printMenuLine("5", "Save allocation to file");
        printMenuLine("6", "Run everything (load → graph → allocate → save)");
        printMenuLine("0", "Exit");

        std::cout << "\n  Status: ";
        std::cout << (s.filesLoaded ? GREEN+"[files loaded]" : RED+"[no files]") << RESET << " ";
        std::cout << (s.graphBuilt  ? GREEN+"[graph built]"  : "") << RESET << " ";
        std::cout << (s.allocated   ? GREEN+"[allocated]"    : "") << RESET << "\n";

        std::cout << YELLOW << "\n  Choice: " << RESET;
        std::string choice;
        std::getline(std::cin, choice);

        if      (choice == "1") actionLoad(s);
        else if (choice == "2") actionShowWebs(s);
        else if (choice == "3") actionBuildGraph(s);
        else if (choice == "4") actionAllocate(s);
        else if (choice == "5") actionSave(s);
        else if (choice == "6") actionRunAll(s);
        else if (choice == "0") { std::cout << "\n  Goodbye!\n\n"; break; }
        else std::cout << RED << "  ✘ Unknown option.\n" << RESET;
    }
}

// ─── Batch mode ───────────────────────────────────────────────────────────────
int runBatch(const std::string &rangesFile,
             const std::string &registersFile,
             const std::string &outputFile) {
    try {
        auto webs   = parseRanges(rangesFile);
        auto config = parseRegisters(registersFile);

        RegisterAllocator alloc(webs, config);
        alloc.buildInterferenceGraph();
        auto result = alloc.allocate();
        alloc.writeOutput(result, outputFile);

        if (!result.feasible) {
            std::cerr << "WARNING: Register allocation infeasible with "
                      << config.numRegisters << " register(s). "
                      << "All webs assigned to memory.\n";
            return 1;
        }
        return 0;
    } catch (const std::exception &e) {
        std::cerr << "ERROR: " << e.what() << "\n";
        return 1;
    }
}
