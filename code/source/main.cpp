/**
* @file main.cpp
 * @brief Entry point for the Compiler Register Allocation Tool.
 *
 * Usage:
 *   Interactive mode:  ./registerAlloc
 *   Batch mode:        ./registerAlloc -b ranges.txt registers.txt allocation.txt
 *
 * In batch mode the program exits with code 0 on success or 1 on error /
 * infeasible allocation.  Error messages are written to stderr.
 */

#include "Menu.h"
#include <iostream>
#include <cstring>

static void printUsage(const char *prog) {
    std::cerr << "Usage:\n"
              << "  Interactive : " << prog << "\n"
              << "  Batch       : " << prog
              << " -b <ranges.txt> <registers.txt> <allocation.txt>\n";
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        // Interactive mode
        runInteractiveMenu();
        return 0;
    }

    if (argc == 5 && std::strcmp(argv[1], "-b") == 0) {
        // Batch mode
        return runBatch(argv[2], argv[3], argv[4]);
    }

    // Bad arguments
    printUsage(argv[0]);
    return 1;
}
