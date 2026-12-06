#include "app.hpp"

namespace ep {
namespace {

std::vector<std::string> dispatch(const Command &command, Store &store, History &log) {
    if (command.op == "ADD") {
        return {addExpense(store, command, log)};
    }
    if (command.op == "UPDATE") {
        return {updateExpense(store, command, log)};
    }
    if (command.op == "DELETE") {
        return {deleteExpense(store, command, log)};
    }
    if (command.op == "BUDGET") {
        return {setBudgetCommand(store, command, log)};
    }
    if (command.op == "QUERY") {
        return runQuery(store, command);
    }
    if (command.op == "TOP") {
        return runTop(store, command);
    }
    if (command.op == "REPORT") {
        return runReport(store, command);
    }
    if (command.op == "UNDO") {
        UndoResult result = undoLast(store, log);
        if (!result.available) {
            return {"ERR HISTORY_EMPTY"};
        }
        return {"OK UNDO " + result.action + " " + result.target};
    }
    return {"ERR CMD"};
}

}  // namespace
}  // namespace ep

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    ep::Store store;
    ep::History log;
    std::string line;
    while (std::getline(std::cin, line)) {
        ep::Command command = ep::parseLine(line);
        if (command.op == "EMPTY") {
            continue;
        }
        if (command.op == "QUIT") {
            break;
        }
        if (command.op == "ERROR") {
            std::cout << command.error << "\n";
            continue;
        }
        std::vector<std::string> output = ep::dispatch(command, store, log);
        for (const std::string &row : output) {
            std::cout << row << "\n";
        }
    }
    return 0;
}
