//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_BASICBLOCK_H
#define DA2026_PRJ2_T07_G01_BASICBLOCK_H

#include <string>
#include <vector>

using namespace std;

struct Instruction {
    int line;
    string rawText;
    vector<string> uses;
    vector<string> defs;
};

struct BasicBlock {
    int id;
    vector<Instruction> instructions;
};

#endif //DA2026_PRJ2_T07_G01_BASICBLOCK_H