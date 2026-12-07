#include "app.h"

void history_begin(State *state, const char *cmd, const char *arg) {
    if (state->history_count >= MAX_HISTORY) {
        for (int index = 0; index < MAX_HISTORY - 1; index += 1) {
            state->history[index] = state->history[index + 1];
        }
        state->history_count = MAX_HISTORY - 1;
    }
    Snapshot *snap = &state->history[state->history_count];
    snap->budget = state->budget;
    snap->tick = state->tick;
    copy_roster(state, snap->roster, &snap->roster_count);
    snap->match_count = state->match_count;
    snap->log_len = state->log_count;
    snprintf(snap->cmd, CMD_CAP, "%s", cmd);
    snprintf(snap->arg, ARG_CAP, "%s", arg);
    state->history_count += 1;
}

void history_commit(State *state) {
    if (state->history_count == 0) {
        return;
    }
    if (state->log_count >= LOG_CAP) {
        return;
    }
    Snapshot *snap = &state->history[state->history_count - 1];
    LogEntry *entry = &state->log[state->log_count];
    entry->seq = state->log_count + 1;
    entry->tick = state->tick;
    snprintf(entry->cmd, CMD_CAP, "%s", snap->cmd);
    snprintf(entry->arg, ARG_CAP, "%s", snap->arg);
    state->log_count += 1;
}

bool history_undo(State *state, char *cmd_out, char *arg_out) {
    if (state->history_count == 0) {
        return false;
    }
    Snapshot *snap = &state->history[state->history_count - 1];
    state->budget = snap->budget;
    state->tick = snap->tick;
    for (int index = 0; index < snap->roster_count; index += 1) {
        state->roster[index] = snap->roster[index];
    }
    state->roster_count = snap->roster_count;
    state->match_count = snap->match_count;
    state->log_count = snap->log_len;
    snprintf(cmd_out, CMD_CAP, "%s", snap->cmd);
    snprintf(arg_out, ARG_CAP, "%s", snap->arg);
    state->history_count -= 1;
    return true;
}

void history_lines(const State *state, char *out, int cap) {
    for (int index = 0; index < state->log_count; index += 1) {
        const LogEntry *entry = &state->log[index];
        out_append(out, cap, "LOG %d %d %s %s", entry->seq, entry->tick,
                   entry->cmd, entry->arg);
    }
    out_append(out, cap, "END %d", state->log_count);
}
