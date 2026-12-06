#include "app.hpp"

void push_snapshot(Engine &engine) {
    Snapshot snapshot = clone_snapshot(engine);
    engine.history.push_back(snapshot);
    if (static_cast<int>(engine.history.size()) > MAX_HISTORY) {
        engine.history.erase(engine.history.begin());
    }
}

int history_depth(const Engine &engine) {
    return static_cast<int>(engine.history.size());
}

std::string cmd_undo(Engine &engine, const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return "ERR SYNTAX";
    }
    if (!engine.initialized || engine.history.empty()) {
        return "ERR NO_UNDO";
    }
    Snapshot snapshot = engine.history.back();
    engine.history.pop_back();
    restore_snapshot(engine, snapshot);
    return "OK UNDO day=" + std::to_string(engine.day) + " animals=" + std::to_string(animal_count(engine));
}
