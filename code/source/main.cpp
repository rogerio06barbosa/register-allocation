//
// Created by Daniel on 13/05/2026.
//

#include "../include/Parser.h"
#include "../include/RegisterAllocator.h"

int main() {
    vector<Variable> variables;
    CompilerConfig config;

    readInputFile("../basic/ranges/ranges1.txt", variables, config);
    readInputFile("../basic/registers/registers2.txt", variables, config);

    return 0;
}