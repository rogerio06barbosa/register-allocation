//
// Created by Daniel on 13/05/2026.
//

#include "../include/Parser.h"
#include "../include/RegisterAllocator.h"

#include <sstream>
#include <iostream>
#include <fstream>
#include <map>
#include <vector>

using namespace std;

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

    liveRange.beginLive = -1;
    liveRange.endLive = -1;

    while (getline(ss, token, ',')) {
        token = trim(token);
        if (token.empty()) continue;

        if (token.back() == '+') {
            liveRange.beginLive = stoi(token);
            token.pop_back();
        } else if (token.back() == '-') {
            liveRange.endLive = stoi(token);
            token.pop_back();
        }

        try {
            liveRange.lines.insert(stoi(token));
        } catch (...) { continue; }
    }
    return !liveRange.lines.empty();
}

void readInputFiles(const string &rangesFile, const string &registersFile, vector<Variable> &variables, CompilerConfig &config) {
    if (!checkTXT_Format(rangesFile)) {
        cerr << "Invalid format: " << rangesFile << endl;
        return;
    }
    if (!checkTXT_Format(registersFile)) {
        cerr << "Invalid format: " << registersFile << endl;
        return;
    }

    ifstream fs_ranges(rangesFile);
    if (!fs_ranges.is_open()) {
        cerr << "Error opening: " << rangesFile << endl;
        return;
    }

    map<string, vector<LiveRange>> varMap;
    string line;
    while (getline(fs_ranges, line)) {
        string trimmedLine = trim(line);
        if (trimmedLine.empty() || trimmedLine[0] == '#') continue;

        string varName;
        LiveRange newRange;
        if (parseLiveRangeLine(trimmedLine, varName, newRange)) {
            bool fused = false;
            // Fusion Logic for connected ranges (e.g., 7- and 7+)
            if (varMap.count(varName)) {
                for (auto &existing : varMap[varName]) {
                    if (!existing.lines.empty() && *existing.lines.rbegin() == *newRange.lines.begin()) {
                        existing.lines.insert(newRange.lines.begin(), newRange.lines.end());
                        existing.endLive = newRange.endLive;
                        fused = true;
                        break;
                    }
                }
            }
            if (!fused) varMap[varName].push_back(newRange);
        }
    }

    fs_ranges.close();

    variables.clear();
    for (auto const& [name, ranges] : varMap) {
        variables.push_back({name, ranges});
    }

    ifstream fs_config(registersFile);
    if (!fs_config.is_open()) {
        cerr << "Error opening: " << rangesFile << endl;
        return;
    }

    config.numRegisters = 0;
    config.algorithm = "";
    config.algorithmParam = 0;

    while (getline(fs_config, line)) {
        string trimmedLine = trim(line);
        if (trimmedLine.empty() || trimmedLine[0] == '#') continue;

        size_t colonPos = trimmedLine.find(':');
        if (colonPos != string::npos) {
            string key = trim(trimmedLine.substr(0, colonPos));
            string val = trim(trimmedLine.substr(colonPos + 1));

            for(char &c : key) c = tolower(c);

            if (key == "registers") {
                config.numRegisters = stoi(val);
            }
            else if (key == "algorithm") {
                size_t comma = val.find(',');
                if (comma != string::npos) {
                    config.algorithm = trim(val.substr(0, comma));

                    for(char &c : config.algorithm) c = tolower(c);

                    config.algorithmParam = stoi(trim(val.substr(comma + 1)));
                } else {
                    config.algorithm = val;

                    for(char &c : config.algorithm) c = tolower(c);
                }
            }
        }
    }

    fs_config.close();
}