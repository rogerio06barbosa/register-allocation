//
// Created by Daniel on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_PARSER_H
#define DA2026_PRJ2_T07_G01_PARSER_H

#include "BasicBlock.h"
#include "../include/RegisterAllocator.h"

#include <string>
#include <vector>

using namespace std;


string trim(const string& str);

bool checkTXT_Format(const string &fname);

void readInputFile(const string &inputFile, vector<Variable> &variables, ProgramConfig &config);

bool parseLiveRangeLine(const string &line, string &varName, LiveRange &liveRange);
#endif // DA2026_PRJ2_T07_G01_PARSER_H