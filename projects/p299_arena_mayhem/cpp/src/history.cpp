#include "app.hpp"

static int parseUndoCount(const std::vector<std::string> &args) {
    if (args.size() > 1) {
        throw CmdError{"SYNTAX"};
    }
    if (args.empty()) {
        return 1;
    }
    return parseBounded(args[0], 1, MAX_UNDO);
}

static void requireUndoDepth(const History &history, int count) {
    if (history.depth() < count) {
        throw CmdError{"NO_UNDO"};
    }
}

static std::string undoMessage(int count, int tick) {
    return "OK UNDO " + std::to_string(count) + " " + std::to_string(tick);
}

std::vector<std::string> doUndo(Arena &arena, History &history, const std::vector<std::string> &args) {
    int count = parseUndoCount(args);
    requireUndoDepth(history, count);
    if (!history.undo(arena, count)) {
        throw CmdError{"NO_UNDO"};
    }
    std::vector<std::string> out;
    out.push_back(undoMessage(count, arena.tick));
    return out;
}
