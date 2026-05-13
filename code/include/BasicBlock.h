//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_BASICBLOCK_H
#define DA2026_PRJ2_T07_G01_BASICBLOCK_H

#include <string>
#include <vector>

struct Instruction {
    int line;
    std::string var;
    bool beginLive;
    bool endLive;

};

struct BasicBlock {
    std::vector<Instruction> instructions;
};

Instruction getInstruction();
void setInstruction(Instruction inst);

#endif //DA2026_PRJ2_T07_G01_BASICBLOCK_H