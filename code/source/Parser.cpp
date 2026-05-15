/**
 * @file parser.cpp
 * @brief Implementation of input file parsing for live ranges and program configuration.
 *
 * Parses a text file containing variable live range declarations and a configuration
 * block specifying the number of registers and the allocation algorithm.
 *
 * Time Complexity of readInputFile: O(L * R) where L = number of lines in the file
 * and R = average number of live range entries per line.
 */

#include "../include/parser.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <algorithm>

using namespace std;

/**
 * @brief Removes leading and trailing whitespace from a string.
 * @param str The input string.
 * @return The trimmed string.
 * Time Complexity: O(n) where n = length of str.
 */
string trim(const string& str) {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

/**
 * @brief Checks that the file name has a .txt extension.
 * @param fname The file name to check.
 * @return True if the extension is .txt, false otherwise.
 * Time Complexity: O(n) where n = length of fname.
 */
bool checkTXT_Format(const string& fname) {
    if (fname.size() < 4) return false;
    return fname.substr(fname.size() - 4) == ".txt";
}

/**
 * @brief Parses a single live range line of the form "varName: n+,m,k-,..."
 *
 * Each token is a line number optionally suffixed with '+' (definition) or '-' (last use).
 * The parsed integers are stored in liveRange.lines; beginLive is set if any token ends
 * with '+', and endLive is set if any token ends with '-'.
 *
 * @param line     The raw input line (after the colon, just the number list).
 * @param varName  Output: the variable name extracted before the colon.
 * @param liveRange Output: the populated LiveRange struct.
 * @return True if the line was successfully parsed, false on malformed input.
 * Time Complexity: O(k) where k = number of comma-separated tokens.
 */
bool parseLiveRangeLine(const string& line, string& varName, LiveRange& liveRange) {
    // Find the colon separating variable name from range list
    size_t colonPos = line.find(':');
    if (colonPos == string::npos) return false;

    varName = trim(line.substr(0, colonPos));
    if (varName.empty()) return false;

    string rangeStr = trim(line.substr(colonPos + 1));
    if (rangeStr.empty()) return false;

    liveRange.lines.clear();
    liveRange.beginLive = false;
    liveRange.endLive   = false;

    stringstream ss(rangeStr);
    string token;
    while (getline(ss, token, ',')) {
        token = trim(token);
        if (token.empty()) continue;

        bool hasDef = false, hasUse = false;
        if (token.back() == '+') { hasDef = true; token.pop_back(); }
        else if (token.back() == '-') { hasUse = true; token.pop_back(); }

        // Validate digits
        if (token.empty() || !all_of(token.begin(), token.end(), ::isdigit))
            return false;

        int lineNum = stoi(token);
        liveRange.lines.push_back(lineNum);
        if (hasDef) liveRange.beginLive = true;
        if (hasUse) liveRange.endLive   = true;
    }

    return !liveRange.lines.empty();
}

/**
 * @brief Reads and parses the combined input file containing live ranges and configuration.
 *
 * The file may contain:
 *  - Comment lines starting with '#'
 *  - Live range lines: "varName: n+,m,k-,..."
 *  - Configuration lines: "registers: N" and "algorithm: <name>[, param]"
 *
 * Live ranges belonging to the same variable are merged into a single Variable entry.
 *
 * @param inputFile  Path to the input text file.
 * @param variables  Output vector of Variable structs populated from the file.
 * @param config     Output ProgramConfig struct populated from the file.
 * @throws runtime_error if the file cannot be opened or contains critical format errors.
 * Time Complexity: O(L * R) where L = lines in file, R = tokens per live range line.
 */
void readInputFile(const string& inputFile, vector<Variable>& variables, ProgramConfig& config) {
    ifstream file(inputFile);
    if (!file.is_open()) {
        throw runtime_error("Cannot open input file: " + inputFile);
    }

    variables.clear();
    config = ProgramConfig();

    string line;
    int lineNumber = 0;

    while (getline(file, line)) {
        lineNumber++;
        line = trim(line);

        if (line.empty() || line[0] == '#') continue;

        if (line.substr(0, 10) == "registers:") {
            string val = trim(line.substr(10));
            try {
                config.numRegisters = stoi(val);
                if (config.numRegisters < 0)
                    throw runtime_error("Line " + to_string(lineNumber) + ": registers must be non-negative.");
            } catch (const invalid_argument&) {
                throw runtime_error("Line " + to_string(lineNumber) + ": invalid register count '" + val + "'.");
            }
            continue;
        }

        if (line.substr(0, 10) == "algorithm:") {
            string rest = trim(line.substr(10));
            size_t commaPos = rest.find(',');
            if (commaPos != string::npos) {
                config.algorithm = trim(rest.substr(0, commaPos));
                string paramStr  = trim(rest.substr(commaPos + 1));
                try {
                    config.algorithmParam = stoi(paramStr);
                } catch (...) {
                    throw runtime_error("Line " + to_string(lineNumber) + ": invalid algorithm parameter '" + paramStr + "'.");
                }
            } else {
                config.algorithm = trim(rest);
            }
            continue;
        }

        string varName;
        LiveRange lr;
        if (!parseLiveRangeLine(line, varName, lr)) {
            cerr << "Warning: skipping malformed line " << lineNumber << ": " << line << "\n";
            continue;
        }

        auto it = find_if(variables.begin(), variables.end(),
                          [&varName](const Variable& v){ return v.name == varName; });
        if (it == variables.end()) {
            Variable v;
            v.name = varName;
            v.liveRanges.push_back(lr);
            variables.push_back(v);
        } else {
            it->liveRanges.push_back(lr);
        }
    }

    if (config.numRegisters == 0 && config.algorithm.empty()) {
        cerr << "Warning: no configuration (registers/algorithm) found in input file.\n";
    }
}