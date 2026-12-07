#include "app.h"

typedef struct {
    State state;
    char label[64];
} Snapshot;

static Snapshot snapshots[MAX_HISTORY];
static int depth = 0;

void clear_history(void) {
    depth = 0;
}

void push_history(const State *state, const char *label) {
    if (depth >= MAX_HISTORY) {
        for (int index = 1; index < depth; index += 1) {
            snapshots[index - 1] = snapshots[index];
        }
        depth -= 1;
    }
    snapshots[depth].state = *state;
    snprintf(snapshots[depth].label, sizeof(snapshots[depth].label), "%s", label);
    depth += 1;
}

int undo(State *state, char *label, size_t label_size) {
    if (depth == 0) {
        return 0;
    }
    depth -= 1;
    *state = snapshots[depth].state;
    snprintf(label, label_size, "%s", snapshots[depth].label);
    return 1;
}
