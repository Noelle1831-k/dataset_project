#include "app.hpp"

History::History() : recorded(0) {}

void History::push(const std::vector<int> &cells) {
    stack.push_back(cells);
    recorded += 1;
    while (static_cast<int>(stack.size()) > MAX_HISTORY) {
        stack.erase(stack.begin());
    }
}

int History::depth() const {
    return static_cast<int>(stack.size());
}

std::string History::undo(Canvas *canvas, long long steps) {
    if (canvas == nullptr) {
        return "NOINIT";
    }
    if (steps <= 0) {
        return "VALUE";
    }
    if (steps > static_cast<long long>(stack.size())) {
        return "UNDO";
    }
    int index = static_cast<int>(stack.size()) - static_cast<int>(steps);
    if (!canvas->fillFrom(stack[static_cast<size_t>(index)])) {
        return "UNDO";
    }
    for (long long i = 0; i < steps; i += 1) {
        stack.pop_back();
    }
    return "";
}

void History::clear() {
    stack.clear();
}
