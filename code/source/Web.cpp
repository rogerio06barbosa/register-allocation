#include "Web.h"
#include <sstream>
#include <map>

Web::Web(const std::string &varName, int id) : varName(varName), id(id) {}

std::string Web::getVarName() const { return varName; }
int Web::getId() const { return id; }

std::vector<ProgramPoint> Web::getPoints() const { return points; }

std::set<int> Web::getLineSet() const {
    std::set<int> s;
    for (auto &p : points) s.insert(p.line);
    return s;
}

void Web::mergePoints(const std::vector<ProgramPoint> &range) {
    // Build a map of existing points for fast lookup
    std::map<int, ProgramPoint *> existing;
    for (auto &p : points) existing.emplace(p.line, nullptr);

    // We'll rebuild from scratch using a map keyed by line
    std::map<int, ProgramPoint> merged;
    for (auto &p : points) merged.emplace(p.line, p);

    for (auto &p : range) {
        auto it = merged.find(p.line);
        if (it == merged.end()) {
            merged.emplace(p.line, p);
        } else {
            // Merge flags: keep the most informative annotation
            it->second.isDef    = it->second.isDef    || p.isDef;
            it->second.isLastUse = it->second.isLastUse || p.isLastUse;
        }
    }

    points.clear();
    for (auto &kv : merged) points.push_back(kv.second);
    std::sort(points.begin(), points.end());
}

void Web::addRange(const std::vector<ProgramPoint> &range) {
    mergePoints(range);
}

bool Web::interferesWith(const Web &other) const {
    // Build a map of points for each web
    // Two webs interfere if they share a line, unless one ends with '-' (lastUse)
    // and the other starts with '+' (def) at that same line.
    std::map<int, ProgramPoint> myMap, otherMap;
    for (auto &p : points)       myMap.emplace(p.line, p);
    for (auto &p : other.points) otherMap.emplace(p.line, p);

    for (auto &kv : myMap) {
        int line = kv.first;
        auto it = otherMap.find(line);
        if (it == otherMap.end()) continue;

        const ProgramPoint &mine  = kv.second;
        const ProgramPoint &theirs = it->second;

        // Non-interference exception:
        // If mine ends here (isLastUse) and theirs starts here (isDef) — or vice versa
        bool mineEnds    = mine.isLastUse  && !mine.isDef;
        bool theirsStarts= theirs.isDef    && !theirs.isLastUse;
        bool theirsEnds  = theirs.isLastUse && !theirs.isDef;
        bool mineStarts  = mine.isDef      && !mine.isLastUse;

        if ((mineEnds && theirsStarts) || (theirsEnds && mineStarts))
            continue; // no interference at this point

        return true; // they share a live point → interfere
    }
    return false;
}

std::string Web::toString() const {
    std::ostringstream oss;
    for (size_t i = 0; i < points.size(); ++i) {
        if (i > 0) oss << ",";
        oss << points[i].line;
        if (points[i].isDef)     oss << "+";
        if (points[i].isLastUse) oss << "-";
    }
    return oss.str();
}
