#include "../include/Menu.h"

using namespace std;

int main(int argc, char* argv[]) {
    Menu appMenu;

    if (argc >= 2 && string(argv[1]) == "-b") {
        return appMenu.runBatchMode(argc, argv);
    }

    appMenu.runInterfaceMode();

    return 0;
}