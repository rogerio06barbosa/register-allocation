//
// Created by Daniel on 13/05/2026.
//

#include "../include/Parser.h"
#include "../include/BasicBlock.h"
#include "../include/RegisterAllocator.h"

#include <sstream>
#include <iostream>
#include <fstream>
#include <map>

using namespace std;

enum class ParseState { NONE, LIVE_RANGES, CONFIG };

string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n\"");
    if (string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n\"");
    return str.substr(first, (last - first + 1));
}

bool checkTXT_Format(const string &fname) {
    return (fname.length() >= 4 && fname.substr(fname.length() - 4) == ".txt");
}

bool parseLiveRangeLine(const string &line, string &varName, LiveRange &liveRange) {
    size_t colonPos = line.find(':');
    if (colonPos == string::npos) return false;

    varName = trim(line.substr(0, colonPos));
    string rangePart = trim(line.substr(colonPos + 1));
    stringstream ss(rangePart);
    string token;

    while (getline(ss, token, ',')) {
        token = trim(token);
        if (token.empty()) continue;

        if (token.back() == '+') {
            liveRange.beginLive = true;
            token.pop_back();
        } else if (token.back() == '-') {
            liveRange.endLive = true;
            token.pop_back();
        }

        try {
            liveRange.lines.push_back(stoi(token));
        } catch (...) { continue; }
    }
    return !liveRange.lines.empty();
}

void readInputFile(const string &inputFile, vector<Instruction> &variables, ProgramConfig &config) {
    if (!checkTXT_Format(inputFile)) {
        cerr << "Invalid format: " << inputFile << endl;
        return;
    }

    ifstream fs(inputFile);
    if (!fs.is_open()) {
        cerr << "Error opening: " << inputFile << endl;
        return;
    }
    map<string, vector<LiveRange>> varMap;
    for (const auto& v : variables) varMap[v.var.name] = v.var.liveRanges;

    ParseState state = ParseState::NONE;
    string line;

    while (getline(fs, line)) {
        string trimmedLine = trim(line);
        if (trimmedLine.empty() || trimmedLine[0] == '#') continue;

        if (trimmedLine == "Live Ranges:") { state = ParseState::LIVE_RANGES; continue; }
        if (trimmedLine == "Config:") { state = ParseState::CONFIG; continue; }

        if (state == ParseState::LIVE_RANGES) {
            string varName;
            LiveRange newRange;
            if (parseLiveRangeLine(trimmedLine, varName, newRange)) {
                bool fused = false;
                // Fusion Logic for connected ranges (e.g., 7- and 7+)
                if (varMap.count(varName)) {
                    for (auto &existing : varMap[varName]) {
                        if (!existing.lines.empty() && existing.lines.back() == newRange.lines.front()) {
                            existing.lines.insert(existing.lines.end(), newRange.lines.begin() + 1, newRange.lines.end());
                            existing.endLive = newRange.endLive;
                            fused = true;
                            break;
                        }
                    }
                }
                if (!fused) varMap[varName].push_back(newRange);
            }
        } else if (state == ParseState::CONFIG) {
            size_t colonPos = trimmedLine.find(':');
            if (colonPos != string::npos) {
                string key = trim(trimmedLine.substr(0, colonPos));
                string val = trim(trimmedLine.substr(colonPos + 1));
                if (key == "registers") config.numRegisters = stoi(val);
                else if (key == "algorithm") {
                    size_t comma = val.find(',');
                    if (comma != string::npos) {
                        config.algorithm = trim(val.substr(0, comma));
                        config.algorithmParam = stoi(trim(val.substr(comma + 1)));
                    } else { config.algorithm = val; }
                }
            }
        }
    }

    variables.clear();
    for (auto const& [name, ranges] : varMap) {
        variables.push_back({0, {name, ranges}});
    }
}