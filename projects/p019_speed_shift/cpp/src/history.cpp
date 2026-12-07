#include "app.hpp"

namespace history {

const int MAX_HISTORY = 1024;

void record(Engine &engine, const std::string &kind, const std::string &id) {
    HistoryEntry entry;
    entry.kind = kind;
    entry.id = id;
    entry.snap = store::snapshot(engine);
    if (static_cast<int>(engine.history.size()) >= MAX_HISTORY) {
        engine.history.erase(engine.history.begin());
    }
    engine.history.push_back(entry);
}

int depth(const Engine &engine) {
    return static_cast<int>(engine.history.size());
}

bool undo(Engine &engine, std::string &kindOut, std::string &idOut) {
    if (engine.history.empty()) {
        return false;
    }
    HistoryEntry entry = engine.history.back();
    engine.history.pop_back();
    store::restore(engine, entry.snap);
    kindOut = entry.kind;
    idOut = entry.id;
    return true;
}

std::vector<std::string> undoCommand(Engine &engine, const std::vector<std::string> &tokens) {
    if (tokens.size() > 1) {
        throw parser::CliError{"EXTRA_ARGS"};
    }
    std::string kind;
    std::string ident;
    if (!undo(engine, kind, ident)) {
        throw parser::CliError{"EMPTY_HISTORY"};
    }
    return {"OK UNDO " + kind + " " + ident + " depth=" + std::to_string(depth(engine))};
}

}  // namespace history
