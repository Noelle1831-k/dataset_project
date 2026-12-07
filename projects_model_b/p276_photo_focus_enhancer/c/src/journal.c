#include "common.h"

int jrn_record(Asset *asset) {
    if (asset->history_count >= JOURNAL_LIMIT) {
        for (int index = 1; index < JOURNAL_LIMIT; index++) {
            asset->history[index - 1] = asset->history[index];
        }
        asset->history_count = JOURNAL_LIMIT - 1;
    }
    asset->history[asset->history_count] = asset->current;
    asset->history_count++;
    return asset->history_count;
}

int jrn_depth(const Asset *asset) {
    return asset->history_count;
}

bool jrn_undo(Asset *asset, int64_t steps) {
    if (steps < 1 || steps > (int64_t)asset->history_count) {
        return false;
    }
    int target = asset->history_count - (int)steps;
    asset->current = asset->history[target];
    asset->history_count = target;
    return true;
}
