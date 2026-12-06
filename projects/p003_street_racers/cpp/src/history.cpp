#include "../src/app.hpp"

int History::size() const {
    return static_cast<int>(stack.size());
}

void History::clear() {
    stack.clear();
}

void History::record(const Race &race) {
    stack.push_back(race.snapshot());
    if (stack.size() > static_cast<std::size_t>(MAX_HISTORY)) {
        stack.erase(stack.begin());
    }
}

void History::discard() {
    if (!stack.empty()) {
        stack.pop_back();
    }
}

int History::undo(Race &race, int count) {
    int popped = 0;
    while (popped < count && !stack.empty()) {
        Snapshot state = stack.back();
        stack.pop_back();
        race.restore(state);
        popped += 1;
    }
    return popped;
}

Result handle_undo(Race &race, History &hist, const std::vector<std::string> &parts) {
    if (!race.initialized) {
        return fail("ERR STATE");
    }
    if (parts.size() != 2) {
        return fail("ERR ARG");
    }
    const std::string &text = parts[1];
    if (text.empty() || text.size() > 4) {
        return fail("ERR ARG");
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return fail("ERR ARG");
        }
    }
    int count = 0;
    for (std::size_t i = 0; i < text.size(); i += 1) {
        count = count * 10 + (text[i] - '0');
    }
    if (count < 1 || count > 100) {
        return fail("ERR ARG");
    }
    int popped = hist.undo(race, count);
    std::vector<std::string> lines;
    lines.push_back("OK UNDO " + std::to_string(popped) + " " +
        std::to_string(race.cars.size()));
    return ok(lines);
}
