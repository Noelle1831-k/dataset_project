#include "common.h"

void snap_free(Snapshot *snap) {
    int64_t index;
    for (index = 0; index < snap->path_count; index++) {
        free(snap->paths[index].ids);
    }
    free(snap->paths);
    free(snap->tiles);
    snap->paths = NULL;
    snap->tiles = NULL;
    snap->tile_count = 0;
    snap->path_count = 0;
}

void jrn_clear(Journal *journal) {
    int64_t index;
    for (index = 0; index < journal->count; index++) {
        snap_free(&journal->frames[index]);
    }
    journal->count = 0;
}

int64_t jrn_size(const Journal *journal) {
    return journal->count;
}

void jrn_record(Journal *journal, Snapshot *snap) {
    if (journal->count >= NC_JOURNAL_DEPTH) {
        snap_free(&journal->frames[0]);
        memmove(&journal->frames[0], &journal->frames[1],
                sizeof(Snapshot) * (size_t)(NC_JOURNAL_DEPTH - 1));
        journal->count = NC_JOURNAL_DEPTH - 1;
    }
    journal->frames[journal->count] = *snap;
    journal->count++;
}

bool jrn_replay(Journal *journal, int64_t count, Snapshot *out) {
    int64_t take;
    int64_t keep;
    if (journal->count == 0) {
        return false;
    }
    take = count < journal->count ? count : journal->count;
    keep = journal->count - take;
    *out = journal->frames[keep];
    journal->count = keep;
    return true;
}
