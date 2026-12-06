#include "app.hpp"

namespace history {

static std::vector<World> snapshots;

void record(const World &world) {
    if (snapshots.size() >= static_cast<size_t>(MAX_HISTORY)) {
        snapshots.erase(snapshots.begin());
    }
    snapshots.push_back(store::copy_world(world));
}

void clear_history() {
    snapshots.clear();
}

int depth() {
    return static_cast<int>(snapshots.size());
}

CommandResult undo_command(World &world, const std::vector<std::string> &tokens) {
    CommandResult result;
    if (tokens.size() != 2) {
        result.ok = false;
        result.data = "ARGS";
        return result;
    }
    int count = 0;
    if (!parser::parse_bounded(tokens[1], 1, MAX_HISTORY, count)) {
        result.ok = false;
        result.data = "TROOPS";
        return result;
    }
    if (count > depth()) {
        result.ok = false;
        result.data = "NO_HISTORY";
        return result;
    }
    for (int step = 0; step < count; step += 1) {
        World snapshot = snapshots.back();
        snapshots.pop_back();
        world.provinces = snapshot.provinces;
    }
    result.ok = true;
    result.data = "UNDO " + std::to_string(count);
    return result;
}

}
