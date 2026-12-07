#include "common.h"

void jrn_push(Journal *journal, const Registry *reg, int user_index) {
    int count = journal->counts[user_index];
    if (count >= MAX_HISTORY) {
        memmove(&journal->snaps[user_index][0], &journal->snaps[user_index][1],
                (size_t)(MAX_HISTORY - 1) * sizeof(User));
        count = MAX_HISTORY - 1;
    }
    journal->snaps[user_index][count] = reg->users[user_index];
    journal->counts[user_index] = count + 1;
}

int jrn_depth(const Journal *journal, int user_index) {
    return journal->counts[user_index];
}

StatusCode jrn_rollback(Journal *journal, int user_index, int steps, User *out,
                        int *remaining, const char **err) {
    int count = journal->counts[user_index];
    if (count == 0) {
        *err = "EMPTY";
        return ST_EMPTY;
    }
    if (steps > count) {
        *err = "RANGE";
        return ST_BAD_ARG;
    }
    int at = count - steps;
    *out = journal->snaps[user_index][at];
    journal->counts[user_index] = at;
    *remaining = at;
    return ST_OK;
}
