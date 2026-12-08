#include "common.h"

static Track snapshots[MAX_JOURNAL];
static int snapshot_count = 0;
static int64_t capture_total = 0;

void jrn_reset(void) {
    snapshot_count = 0;
    capture_total = 0;
}

static int count_for_id(const char *id) {
    int count = 0;
    for (int index = 0; index < snapshot_count; ++index) {
        if (strcmp(snapshots[index].id, id) == 0) count += 1;
    }
    return count;
}

static void remove_at(int position) {
    if (position < 0 || position >= snapshot_count) return;
    if (position + 1 < snapshot_count) {
        memmove(&snapshots[position], &snapshots[position + 1],
                (size_t)(snapshot_count - position - 1) * sizeof(Track));
    }
    snapshot_count -= 1;
}

void jrn_capture(const Track *track) {
    if (snapshot_count >= MAX_JOURNAL) remove_at(0);
    snapshots[snapshot_count] = *track;
    snapshot_count += 1;
    capture_total += 1;
    while (count_for_id(track->id) > 128) {
        int oldest = -1;
        for (int index = 0; index < snapshot_count; ++index) {
            if (strcmp(snapshots[index].id, track->id) == 0) {
                oldest = index;
                break;
            }
        }
        remove_at(oldest);
    }
}

bool jrn_rollback(const char *id, Track *restored) {
    for (int index = snapshot_count - 1; index >= 0; --index) {
        if (strcmp(snapshots[index].id, id) == 0) {
            *restored = snapshots[index];
            remove_at(index);
            capture_total += 1;
            return true;
        }
    }
    return false;
}

int jrn_depth(const char *id) {
    return count_for_id(id);
}

int64_t jrn_total_captures(void) {
    return capture_total;
}
