#ifndef WEB_H
#define WEB_H

#include <string>
#include <vector>
#include <set>
#include <algorithm>

/**
 * @brief Represents a program point in a live range.
 *
 * A program point is a line number annotated with optional '+' (definition)
 * or '-' (last use) markers.
 */
struct ProgramPoint {
    int line;       ///< The program line number.
    bool isDef;     ///< True if this point is a definition ('+').
    bool isLastUse; ///< True if this point is a last use ('-').

    ProgramPoint(int l, bool def, bool use) : line(l), isDef(def), isLastUse(use) {}

    bool operator<(const ProgramPoint &o) const { return line < o.line; }
    bool operator==(const ProgramPoint &o) const { return line == o.line; }
};

/**
 * @brief Represents a live web, i.e., the union of overlapping live ranges
 *        for a given variable.
 *
 * A web groups together live ranges of the same variable that share at least
 * one common program point, forming a connected unit for register allocation.
 */
class Web {
public:
    /**
     * @brief Constructs a Web with the given variable name and ID.
     * @param varName The variable name this web belongs to.
     * @param id      Unique numeric ID assigned to this web.
     */
    Web(const std::string &varName, int id);

    /** @brief Gets the variable name. @return Variable name string. */
    std::string getVarName() const;

    /** @brief Gets the unique web ID. @return The web ID. */
    int getId() const;

    /** @brief Gets all program points in this web (sorted). @return Sorted vector of ProgramPoints. */
    std::vector<ProgramPoint> getPoints() const;

    /** @brief Gets the set of raw line numbers covered by this web. @return Set of line numbers. */
    std::set<int> getLineSet() const;

    /**
     * @brief Adds a live range (list of program points) to this web.
     * @param range The live range to merge into this web.
     */
    void addRange(const std::vector<ProgramPoint> &range);

    /**
     * @brief Checks whether this web overlaps with another web.
     *
     * Two webs overlap (interfere) if they share at least one program point,
     * except when one ends with a last-use ('-') at the exact point where the
     * other begins with a definition ('+') — these do NOT interfere.
     *
     * @param other The other web to check against.
     * @return True if the webs interfere.
     */
    bool interferesWith(const Web &other) const;

    /**
     * @brief Formats this web's points as a string for output.
     *
     * Points are sorted in ascending order and annotated with '+'/'-' markers.
     * @return A formatted string, e.g. "1+,2,3,4,5,6-".
     */
    std::string toString() const;

private:
    std::string varName;             ///< Variable name.
    int id;                          ///< Unique web identifier.
    std::vector<ProgramPoint> points; ///< All program points, sorted.

    void mergePoints(const std::vector<ProgramPoint> &range);
};

#endif // WEB_H
