#include "app.hpp"

void pushSnapshot(Canvas &canvas) {
    Snapshot snapshot;
    snapshot.colors = canvas.colors;
    snapshot.owners = canvas.owners;
    if (canvas.history.size() >= static_cast<std::size_t>(HISTORY_LIMIT)) {
        canvas.history.erase(canvas.history.begin());
    }
    canvas.history.push_back(std::move(snapshot));
}

void restoreSnapshot(Canvas &canvas, const Snapshot &snapshot) {
    canvas.colors = snapshot.colors;
    canvas.owners = snapshot.owners;
}

std::vector<std::string> commandUndo(Engine &state, const std::vector<std::string> &args) {
    if (!state.hasCanvas()) {
        return {"ERR NO_CANVAS"};
    }
    if (args.size() > 1) {
        return {"ERR SYNTAX"};
    }
    int steps = 1;
    if (args.size() == 1) {
        IntResult parsed = parseInteger(args[0], 1, HISTORY_LIMIT);
        if (!parsed.ok) {
            return {"ERR " + parsed.error};
        }
        steps = parsed.value;
    }
    Canvas &canvas = state.getCanvas();
    if (canvas.history.empty()) {
        return {"ERR NO_HISTORY"};
    }
    int count = std::min(steps, static_cast<int>(canvas.history.size()));
    Snapshot snapshot = canvas.history.back();
    for (int index = 0; index < count; index += 1) {
        snapshot = std::move(canvas.history.back());
        canvas.history.pop_back();
    }
    restoreSnapshot(canvas, snapshot);
    return {"OK UNDO " + std::to_string(count) + " " + std::to_string(canvas.history.size())};
}
