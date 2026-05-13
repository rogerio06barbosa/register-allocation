//
// Created by Daniel on 13/05/2026.
//

#include "../include/data_structures/Graph.h"
#include "../include/parser.h"
#include "../include/RegisterAllocator.h"
#include <sstream>
#include <iostream>
#include <fstream>
#include <cctype>

int main() {
    vector<Variable> variables;
    ProgramConfig config;

    readInputFile("live_ranges.txt", variables, config);

    readInputFile("registers.txt", variables, config);

    return 0;
}