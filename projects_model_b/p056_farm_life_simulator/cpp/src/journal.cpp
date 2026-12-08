#include "common.hpp"

using namespace std;
using namespace engine;

void engine::jrn_reset(Journal &log, const Registry &reg) {
    log.snaps.clear();
    log.snaps.push_back(reg_snapshot(reg));
    log.note = "init";
}

int engine::jrn_push(Journal &log, const Registry &reg) {
    log.snaps.push_back(reg_snapshot(reg));
    if (static_cast<int>(log.snaps.size()) > MAX_DEPTH) {
        log.snaps.pop_front();
    }
    return static_cast<int>(log.snaps.size());
}

int engine::jrn_depth(const Journal &log) {
    return static_cast<int>(log.snaps.size());
}

int engine::jrn_rollback(Journal &log, Registry &reg, i64 steps) {
    int depth = jrn_depth(log);
    if (steps < 1 || steps >= static_cast<i64>(depth)) {
        return 0;
    }
    int target = depth - 1 - static_cast<int>(steps);
    reg_restore(reg, log.snaps[static_cast<size_t>(target)]);
    while (static_cast<int>(log.snaps.size()) > target + 1) {
        log.snaps.pop_back();
    }
    log.note = "rollback";
    return static_cast<int>(log.snaps.size());
}
