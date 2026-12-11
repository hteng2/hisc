#include "cmds/dump.h"
#include <cassert>
#include <print>
#include <string>
#include <vector>

void printUsage() {
    std::println("Usage:");
    std::println("    hisc dump <file> --- prints binary in readable assembly");
}

int main(int argc, char **argv) {
    std::vector<std::string> args;
    for (int i = 0; i < argc; i++) {
        args.emplace_back(argv[i]);
    }

    if (argc <= 1) {
        printUsage();
        return 1;
    }

    assert(argc >= 2);

    if (args[1] == "dump") {
        if (argc != 3) {
            printUsage();
            return 1;
        }
        return dump(args[2]);
    } else {
        printUsage();
        return 1;
    }
}
