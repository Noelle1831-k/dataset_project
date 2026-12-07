#include "app.hpp"

#include <cctype>
#include <iostream>
#include <string>
#include <vector>

namespace {

std::string upperCommand(const std::string &token) {
    std::string command;
    for (char ch : token) {
        command.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(ch))));
    }
    return command;
}

}  // namespace

int main(void) {
    State state;
    state.initialized = false;
    state.budget = 0;
    state.capacity = 0;
    state.step = 0;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::vector<std::string> tokens = splitLine(raw);
        if (tokens.empty()) {
            continue;
        }
        std::string command = upperCommand(tokens[0]);
        try {
            if (command == "QUIT") {
                requireCount(tokens, 1);
                std::cout << "OK QUIT\n";
                return 0;
            }
            if (command == "INIT") {
                requireCount(tokens, 3);
                int budget = parseIntRange(tokens[1], 0, 1000000000);
                int capacity = parseIntRange(tokens[2], 1, 16);
                state = createState(budget, capacity);
                std::cout << "OK INIT " << budget << " " << capacity << "\n";
                continue;
            }
            if (!state.initialized) {
                std::cout << "ERR NOT_INIT\n";
                continue;
            }
            if (command == "HIRE") {
                requireCount(tokens, 5);
                int id = parseIntRange(tokens[1], 1, 1000000000);
                std::string role = parseWord(tokens[2], 16);
                int skill = parseIntRange(tokens[3], 0, 100);
                int wage = parseIntRange(tokens[4], 1, 10000);
                hireEmployee(state, id, role, skill, wage);
                std::cout << "OK HIRE " << id << "\n";
            } else if (command == "ASSIGN") {
                requireCount(tokens, 5);
                int id = parseIntRange(tokens[1], 1, 1000000000);
                std::string task = parseWord(tokens[2], 16);
                int priority = parseIntRange(tokens[3], 1, 5);
                int effort = parseIntRange(tokens[4], 1, 100);
                assignTask(state, id, task, priority, effort);
                std::cout << "OK ASSIGN " << id << " " << task << " " << priority << " " << effort << "\n";
            } else if (command == "FEEDBACK") {
                requireCount(tokens, 3);
                int id = parseIntRange(tokens[1], 1, 1000000000);
                int delta = parseIntRange(tokens[2], -20, 20);
                int perf = giveFeedback(state, id, delta);
                std::cout << "OK FEEDBACK " << id << " " << perf << "\n";
            } else if (command == "TRAIN") {
                requireCount(tokens, 3);
                int id = parseIntRange(tokens[1], 1, 1000000000);
                int program = parseIntRange(tokens[2], 1, 3);
                int skill = trainEmployee(state, id, program);
                std::cout << "OK TRAIN " << id << " " << skill << " " << state.budget << "\n";
            } else if (command == "FIRE") {
                requireCount(tokens, 2);
                int id = parseIntRange(tokens[1], 1, 1000000000);
                fireEmployee(state, id);
                std::cout << "OK FIRE " << id << "\n";
            } else if (command == "TICK") {
                requireCount(tokens, 1);
                int completed = runTick(state);
                std::cout << "OK TICK " << state.step << " " << state.budget << " " << completed << "\n";
            } else if (command == "UNDO") {
                requireCount(tokens, 1);
                std::string label;
                if (!undoHistory(state, label)) {
                    std::cout << "ERR STATE\n";
                } else {
                    std::cout << "OK UNDO " << label << "\n";
                }
            } else if (command == "LIST") {
                requireCount(tokens, 1);
                std::vector<std::string> records = listRecords(state);
                std::cout << "OK LIST " << records.size() << "\n";
                for (const std::string &record : records) {
                    std::cout << record << "\n";
                }
            } else if (command == "QUERY") {
                requireCount(tokens, 2);
                std::string role = parseWord(tokens[1], 16);
                std::vector<Employee> matches = queryRole(state, role);
                std::cout << "OK QUERY " << matches.size() << "\n";
                for (const Employee &emp : matches) {
                    std::cout << employeeLine(emp) << "\n";
                }
            } else if (command == "RANK") {
                requireCount(tokens, 2);
                int limit = parseIntRange(tokens[1], 1, 100);
                std::vector<std::pair<Employee, int>> entries = ranked(state, limit);
                std::cout << "OK RANK " << entries.size() << "\n";
                int place = 1;
                for (const std::pair<Employee, int> &entry : entries) {
                    std::cout << "R " << place << " " << entry.first.id << " " << entry.second << "\n";
                    place += 1;
                }
            } else if (command == "STATS") {
                requireCount(tokens, 1);
                std::cout << statsLine(state) << "\n";
            } else {
                std::cout << "ERR CMD\n";
            }
        } catch (const CliError &err) {
            std::cout << "ERR " << err.code << "\n";
        }
    }
    return 0;
}
