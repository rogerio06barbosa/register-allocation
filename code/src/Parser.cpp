#include "Parser.h"
#include <fstream>
#include <sstream>
#include <map>
#include <algorithm>
#include <iostream>

// ─── helpers ────────────────────────────────────────────────────────────────

static std::string trim(const std::string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

/**
 * @brief Parses a comma-separated list of program points from a string.
 *        Each token may end with '+', '-', or neither.
 */
static std::vector<ProgramPoint> parsePointList(const std::string &s) {
    std::vector<ProgramPoint> pts;
    std::istringstream ss(s);
    std::string token;
    while (std::getline(ss, token, ',')) {
        token = trim(token);
        if (token.empty()) continue;
        bool isDef = false, isLastUse = false;
        if (!token.empty() && token.back() == '+') { isDef = true;     token.pop_back(); }
        if (!token.empty() && token.back() == '-') { isLastUse = true;  token.pop_back(); }
        try {
            int line = std::stoi(token);
            if (line <= 0) throw std::runtime_error("Non-positive line number: " + token);
            pts.emplace_back(line, isDef, isLastUse);
        } catch (const std::invalid_argument &) {
            throw std::runtime_error("Invalid line number token: '" + token + "'");
        }
    }
    if (pts.empty()) throw std::runtime_error("Empty program-point list in: '" + s + "'");
    return pts;
}

// ─── parseRanges ─────────────────────────────────────────────────────────────

std::vector<Web> parseRanges(const std::string &filename) {
    std::ifstream file(filename);
    if (!file.is_open())
        throw std::runtime_error("Cannot open ranges file: " + filename);

    // varName -> list of raw ranges (each range = sorted vector of ProgramPoints)
    std::map<std::string, std::vector<std::vector<ProgramPoint>>> rawRanges;

    std::string line;
    int lineNo = 0;
    while (std::getline(file, line)) {
        ++lineNo;
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        // Split on first ':'
        size_t colon = line.find(':');
        if (colon == std::string::npos)
            throw std::runtime_error("Malformed line " + std::to_string(lineNo) +
                                     " (missing ':'): " + line);

        std::string varName = trim(line.substr(0, colon));
        std::string pointStr = trim(line.substr(colon + 1));
        if (varName.empty())
            throw std::runtime_error("Empty variable name on line " + std::to_string(lineNo));

        auto pts = parsePointList(pointStr);
        std::sort(pts.begin(), pts.end());
        rawRanges[varName].push_back(pts);
    }

    // ── Merge ranges into webs using Union-Find on program points ──────────
    // For each variable we greedily merge ranges that share any point,
    // OR where one range ends at line L and another starts at L (the i=i+1 rule).
    std::vector<Web> webs;
    int webId = 0;

    for (auto &[varName, ranges] : rawRanges) {
        // Build a list of web-candidates; start with each range as its own web.
        std::vector<std::vector<ProgramPoint>> webCandidates = ranges;

        bool merged = true;
        while (merged) {
            merged = false;
            for (size_t i = 0; i < webCandidates.size(); ++i) {
                for (size_t j = i + 1; j < webCandidates.size(); ++j) {
                    // Check overlap or adjacency
                    std::set<int> linesI, linesJ;
                    for (auto &p : webCandidates[i]) linesI.insert(p.line);
                    for (auto &p : webCandidates[j]) linesJ.insert(p.line);

                    bool shouldMerge = false;

                    // Direct overlap
                    for (int l : linesI) if (linesJ.count(l)) { shouldMerge = true; break; }

                    // Adjacency: i ends at L with '-', j starts at L with '+'
                    if (!shouldMerge) {
                        for (auto &pi : webCandidates[i]) {
                            if (!pi.isLastUse) continue;
                            for (auto &pj : webCandidates[j]) {
                                if (pj.isDef && pj.line == pi.line) { shouldMerge = true; break; }
                            }
                            if (shouldMerge) break;
                        }
                    }
                    // Adjacency: j ends at L, i starts at L
                    if (!shouldMerge) {
                        for (auto &pj : webCandidates[j]) {
                            if (!pj.isLastUse) continue;
                            for (auto &pi : webCandidates[i]) {
                                if (pi.isDef && pi.line == pj.line) { shouldMerge = true; break; }
                            }
                            if (shouldMerge) break;
                        }
                    }

                    if (shouldMerge) {
                        // Merge j into i
                        std::map<int, ProgramPoint> mergedMap;
                        for (auto &p : webCandidates[i]) mergedMap.emplace(p.line, p);
                        for (auto &p : webCandidates[j]) {
                            auto it = mergedMap.find(p.line);
                            if (it == mergedMap.end()) {
                                mergedMap.emplace(p.line, p);
                            } else {
                                it->second.isDef     = it->second.isDef     || p.isDef;
                                it->second.isLastUse = it->second.isLastUse || p.isLastUse;
                            }
                        }
                        webCandidates[i].clear();
                        for (auto &kv : mergedMap) webCandidates[i].push_back(kv.second);
                        std::sort(webCandidates[i].begin(), webCandidates[i].end());
                        webCandidates.erase(webCandidates.begin() + j);
                        merged = true;
                        break;
                    }
                }
                if (merged) break;
            }
        }

        for (auto &pts : webCandidates) {
            Web w(varName, webId++);
            w.addRange(pts);
            webs.push_back(w);
        }
    }

    return webs;
}

// ─── parseRegisters ──────────────────────────────────────────────────────────

RegisterConfig parseRegisters(const std::string &filename) {
    std::ifstream file(filename);
    if (!file.is_open())
        throw std::runtime_error("Cannot open registers file: " + filename);

    RegisterConfig cfg;
    cfg.numRegisters  = -1;
    cfg.algorithm     = "basic";
    cfg.algorithmParam = 0;

    std::string line;
    int lineNo = 0;
    while (std::getline(file, line)) {
        ++lineNo;
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;

        size_t colon = line.find(':');
        if (colon == std::string::npos) continue;

        std::string key = trim(line.substr(0, colon));
        std::string val = trim(line.substr(colon + 1));

        if (key == "registers") {
            try { cfg.numRegisters = std::stoi(val); }
            catch (...) { throw std::runtime_error("Invalid register count: " + val); }
            if (cfg.numRegisters < 1)
                throw std::runtime_error("Number of registers must be >= 1");
        } else if (key == "algorithm") {
            // May be "basic", "spilling, 2", "splitting, 2", "free"
            size_t comma = val.find(',');
            if (comma == std::string::npos) {
                cfg.algorithm = trim(val);
            } else {
                cfg.algorithm = trim(val.substr(0, comma));
                try { cfg.algorithmParam = std::stoi(trim(val.substr(comma + 1))); }
                catch (...) { throw std::runtime_error("Invalid algorithm parameter: " + val); }
            }
        }
    }

    if (cfg.numRegisters < 0)
        throw std::runtime_error("Missing 'registers' field in: " + filename);

    return cfg;
}
