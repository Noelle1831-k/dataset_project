#include "common.hpp"

#include <iostream>
#include <istream>
#include <string>
#include <vector>

namespace engine {
namespace {

Outcome dispatch(OperationEngine& engine,
                 const std::vector<std::string>& tokens) {
    const std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    const std::string& command = tokens.front();
    if (command == "REGISTER") {
        return engine.registerEvent(args);
    }
    if (command == "VENDOR") {
        return engine.vendor(args);
    }
    if (command == "RECOMMEND") {
        return engine.recommend(args);
    }
    if (command == "BOOK") {
        return engine.book(args);
    }
    if (command == "FILTER") {
        return engine.filter(args);
    }
    if (command == "REPORT") {
        return engine.report(args);
    }
    if (command == "ROLLBACK") {
        return engine.rollback(args);
    }
    Outcome outcome;
    outcome.status = Status::Cmd;
    return outcome;
}

bool isTerminator(const std::string& command) {
    return command == "EXIT" || command == "QUIT";
}

}  // namespace

int run(std::istream& input) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    std::string line;
    while (std::getline(input, line)) {
        const std::vector<std::string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (isTerminator(tokens.front())) {
            break;
        }
        const Outcome outcome = dispatch(engine, tokens);
        if (outcome.status == Status::Ok) {
            for (const std::string& output : outcome.lines) {
                std::cout << output << '\n';
            }
        } else {
            std::cout << statusCode(outcome.status) << '\n';
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    return engine::run(std::cin);
}
