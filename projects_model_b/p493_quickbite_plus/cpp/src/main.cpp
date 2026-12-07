#include "common.hpp"

namespace {
bool isBlank(const std::string &raw) {
    return raw.find_first_not_of(" \t\r\n\v\f") == std::string::npos;
}

bool knownCommand(const std::string &command) {
    return command == "REGISTER" || command == "UPDATE" || command == "REMOVE" ||
           command == "FILTER" || command == "PLAN" || command == "ROLLBACK" ||
           command == "REPORT";
}
}  // namespace

int main() {
    using namespace engine;
    Registry reg;
    Journal log;
    OperationEngine operations(reg, log);
    std::string raw;
    while (std::getline(std::cin, raw)) {
        if (isBlank(raw)) continue;
        std::string command;
        std::map<std::string, std::string> pairs;
        if (!lexer::parseLine(raw, command, pairs)) {
            std::cout << "ERR SYNTAX\n";
            continue;
        }
        if (command == "EXIT" || command == "QUIT") {
            if (!pairs.empty()) {
                std::cout << "ERR BAD_ARG\n";
                continue;
            }
            break;
        }
        reg.noteCommand();
        if (!knownCommand(command)) {
            std::cout << "ERR UNKNOWN_CMD\n";
            continue;
        }
        std::vector<std::string> lines;
        Status status = Status::Internal;
        try {
            status = operations.dispatch(command, pairs, lines);
        } catch (...) {
            status = Status::Internal;
        }
        if (status != Status::Ok) {
            std::cout << "ERR " << statusName(status) << '\n';
            continue;
        }
        for (const std::string &line : lines) {
            std::cout << line << '\n';
        }
    }
    return 0;
}
