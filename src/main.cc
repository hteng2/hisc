#include "cmds/compile.h"
#include "cmds/dump.h"
#include <cassert>
#include <print>
#include <string>
#include <vector>

void printUsage() {
    std::println("Usage:");
    std::println("    hisc dump <file> --- prints binary in readable assembly");
    std::println("    hisc compile <in_file> <out_file> --- compiles readable "
                 "assembly to binary");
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
    } else if (args[1] == "compile") {
        if (argc != 4) {
            printUsage();
            return 1;
        }
        auto res = compile(args[2], args[3]);
        if (!res) {
            return 1;
        }
        return 0;
    } else {
        printUsage();
        return 1;
    }
}
