#include "common.hpp"

#include <iostream>
#include <string>

namespace engine {

namespace {

bool is_separator(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' ||
           ch == '\r' || ch == '\v' || ch == '\f';
}

std::string trim(const std::string& text) {
    std::size_t begin = 0;
    while (begin < text.size() && is_separator(text[begin])) {
        ++begin;
    }
    std::size_t end = text.size();
    while (end > begin && is_separator(text[end - 1])) {
        --end;
    }
    return text.substr(begin, end - begin);
}

std::vector<std::string> dispatch(OperationEngine& engine, Registry& registry,
                                  const std::string& command,
                                  const Pairs& pairs) {
    if (command == "TASK") {
        return engine.task(pairs);
    }
    if (command == "SLOT") {
        return engine.slot(pairs);
    }
    if (command == "PROGRESS") {
        return engine.progress(pairs);
    }
    if (command == "HABIT") {
        return engine.habit(pairs);
    }
    if (command == "ROLLBACK") {
        return engine.rollback(pairs);
    }
    if (command == "QUERY") {
        return query(registry, pairs);
    }
    if (command == "REPORT") {
        if (!pairs.empty()) {
            return {"ERR SYNTAX"};
        }
        return {report(registry)};
    }
    return {"ERR COMMAND"};
}

}  // namespace

int run() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    std::string raw;
    while (std::getline(std::cin, raw)) {
        const std::string line = trim(raw);
        if (line.empty()) {
            continue;
        }
        std::size_t split = 0;
        while (split < line.size() && !is_separator(line[split])) {
            ++split;
        }
        const std::string command = line.substr(0, split);
        std::size_t rest_begin = split;
        while (rest_begin < line.size() && is_separator(line[rest_begin])) {
            ++rest_begin;
        }
        const std::string rest = line.substr(rest_begin);
        if (command == "EXIT" || command == "QUIT") {
            if (!rest.empty()) {
                std::cout << "ERR SYNTAX\n";
                continue;
            }
            return 0;
        }
        Pairs pairs;
        if (!tokenize(rest, pairs)) {
            std::cout << "ERR SYNTAX\n";
            continue;
        }
        const std::vector<std::string> lines =
            dispatch(engine, registry, command, pairs);
        for (const std::string& output : lines) {
            std::cout << output << '\n';
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    std::ios::sync_with_stdio(false);
    return engine::run();
}
