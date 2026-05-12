#ifndef PARSER_H
#define PARSER_H

#include "Web.h"
#include <string>
#include <vector>
#include <stdexcept>

/**
 * @brief Holds the configuration read from a registers input file.
 */
struct RegisterConfig {
    int numRegisters;       ///< Number of available physical registers.
    std::string algorithm;  ///< Algorithm variant: "basic", "splitting", "spilling", "free".
    int algorithmParam;     ///< Optional numeric parameter for splitting/spilling (0 if unused).
};

/**
 * @brief Parses the live-ranges input file and produces a list of Webs.
 *
 * Parsing rules:
 * - Lines starting with '#' are comments and are ignored.
 * - Each non-comment line has the form:  varName: p1,p2,...,pN
 *   where each pi is a line number optionally suffixed with '+' (def) or '-' (last use).
 * - Live ranges of the same variable are merged into webs using a greedy
 *   union-find approach: two ranges are merged when they share at least one
 *   program point, or when one ends and the other begins at the same line
 *   (i=i+1 case described in the spec).
 *
 * @param filename Path to the ranges text file.
 * @return Vector of constructed Web objects.
 * @throws std::runtime_error on file-open failure or malformed input.
 *
 * Time complexity: O(R * P * log P) where R = number of range lines,
 *                  P = average points per range.
 */
std::vector<Web> parseRanges(const std::string &filename);

/**
 * @brief Parses the registers configuration input file.
 *
 * @param filename Path to the registers text file.
 * @return A RegisterConfig populated from the file.
 * @throws std::runtime_error on file-open failure or missing required fields.
 *
 * Time complexity: O(L) where L = number of lines in the file.
 */
RegisterConfig parseRegisters(const std::string &filename);

#endif // PARSER_H
