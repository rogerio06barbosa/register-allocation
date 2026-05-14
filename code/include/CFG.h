//
// Created by roger on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_CFG_H
#define DA2026_PRJ2_T07_G01_CFG_H

#include "BasicBlock.h"

#include <vector>

struct CFG {
    std::vector<BasicBlock*> successors;   // Para o grafo de fluxo (CFG)
    std::vector<BasicBlock*> predecessors;
};



#endif //DA2026_PRJ2_T07_G01_CFG_H