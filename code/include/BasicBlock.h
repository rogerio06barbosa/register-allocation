//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_BASICBLOCK_H
#define DA2026_PRJ2_T07_G01_BASICBLOCK_H

#include <string>
#include <vector>

using namespace std;

struct LiveRange {
    vector<int> lines;
    bool beginLive;
    bool endLive;
};

struct Variable {
    string name;
    vector<LiveRange> liveRanges;
};

struct Instruction {
    int line;
    Variable var;

};

struct BasicBlock {
    int id;
    vector<Instruction> instructions;
};

Instruction getInstruction();
void setInstruction(Instruction inst);

#endif //DA2026_PRJ2_T07_G01_BASICBLOCK_H