//
// Created by Daniel on 13/05/2026.
//

#ifndef DA2026_PRJ2_T07_G01_PARSER_H
#define DA2026_PRJ2_T07_G01_PARSER_H

#include "RegisterAllocator.h"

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
 * @brief Reads the input file and extracts variables and Configuration data.
 * @param rangesFile The path to the TXT file containing the live ranges.
 * @param registersFile The path to the TXT file containing register configuration.
 * @param variables Reference to the vector<Variable> that will store the parsed variables.
 * @param config Reference to the CompilerConfig object that will store configuration.
 * @complexity O(L), where L is the total number of lines in the input files.
 */
void readInputFiles(const string &rangesFile, const string &registersFile, vector<Variable> &variables, CompilerConfig &config);

/**
 * @brief Parses a single line representing a variable's live range.
 * * Extracts the variable name and builds the corresponding LiveRange object
 * by reading the comma-separated sequence of execution steps.
 * * @param line The string line read from the file.
 * @param varName Reference to a string where the parsed variable name will be stored.
 * @param liveRange Reference to the LiveRange object to be populated.
 * @return True if the parsing was successful and valid, false otherwise.
 */
bool parseLiveRangeLine(const string &line, string &varName, LiveRange &liveRange);

#endif // DA2026_PRJ2_T07_G01_PARSER_H