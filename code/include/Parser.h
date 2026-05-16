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

/**
 * @brief Trims leading and trailing whitespace and quotes from a string.
 * @param str The string to be trimmed.
 * @return The trimmed string.
 */
string trim(const string& str);

/**
 * @brief Checks if the provided file name has a valid .txt extension.
 * @param fname The file name to check.
 * @return True if the file ends in .txt, false otherwise.
 */
bool checkTXT_Format(const string &fname);

/**
 * @brief Reads the input file and extracts Instructions and ProgramConfig.
 * @param inputFile The path to the TXT input file to be read.
 * @param variables Reference to the vector<Variable> object that will store the parsed variables.
 * @param config Reference to the CompilerConfig object that will store the parsed data of registers and algorithm configurations.
* @complexity O(L), where L is the total number of lines in the input file. String splitting and insertions take an amortized O(1) time per line.
 */
void readInputFiles(const string &rangesFile, const string &registersFile, vector<Variable> &variables, CompilerConfig &config);

bool parseLiveRangeLine(const string &line, string &varName, LiveRange &liveRange);
#endif // DA2026_PRJ2_T07_G01_PARSER_H