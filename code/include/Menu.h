#ifndef MENU_H
#define MENU_H

#include <string>

/**
 * @brief Must be called once at startup with argv[0].
 *        Resolves the project's "data/" folder regardless of the working
 *        directory (handles CLion running from cmake-build-debug/).
 */
void initDataDir(const std::string &argv0);

/**
 * @brief Runs the interactive command-line menu.
 */
void runInteractiveMenu();

/**
 * @brief Runs the tool in batch mode (non-interactive).
 * @return 0 on success, 1 on error or infeasible allocation.
 */
int runBatch(const std::string &rangesFile,
             const std::string &registersFile,
             const std::string &outputFile);

#endif // MENU_H
