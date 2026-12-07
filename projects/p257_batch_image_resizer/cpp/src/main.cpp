#include "app.hpp"

#include <iostream>

static void emitMutation(State &state, const ParsedCommand &parsed) {
    std::map<int, Image> saved = snapshotImages(state);
    std::string line = applyMutation(state, parsed.command, parsed.args);
    recordHistory(state, parsed.command, saved);
    std::cout << "OK " << line << '\n';
}

static void execute(State &state, const ParsedCommand &parsed) {
    if (isMutation(parsed.command)) {
        emitMutation(state, parsed);
        return;
    }
    if (parsed.command == "UNDO") {
        std::string label = undoHistory(state);
        std::cout << "OK UNDO " << label << '\n';
        return;
    }
    if (parsed.command == "LIST") {
        std::string status = "";
        if (!parsed.args.empty()) {
            status = parsed.args[0];
        }
        std::vector<std::string> lines = listLines(state, status);
        for (std::size_t i = 0; i < lines.size(); i += 1) {
            std::cout << lines[i] << '\n';
        }
        return;
    }
    if (parsed.command == "RANK") {
        long long limit = parseInteger(parsed.args[0]);
        std::vector<std::string> lines = rankLines(state, limit);
        for (std::size_t i = 0; i < lines.size(); i += 1) {
            std::cout << lines[i] << '\n';
        }
        return;
    }
    if (parsed.command == "STATS") {
        std::cout << statsLine(state) << '\n';
    }
}

int main() {
    State state;
    std::string line;
    while (std::getline(std::cin, line)) {
        try {
            ParsedCommand parsed = parseCommand(line);
            if (parsed.command.empty()) {
                continue;
            }
            if (parsed.command == "QUIT") {
                break;
            }
            execute(state, parsed);
        } catch (const CliError &error) {
            std::cout << "ERR " << error.code << '\n';
        }
    }
    return 0;
}
