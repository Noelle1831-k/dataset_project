#include "app.h"

void query_id(const GameState *state, int pid, char *out, size_t cap) {
    if (!valid_id(state, pid)) {
        snprintf(out, cap, "ERR ID");
        return;
    }
    const Province *province = &state->provinces[pid - 1];
    snprintf(out, cap, "PROV %d %c %s %d %d %d %d", province->pid,
             province->owner, TERRAIN_NAMES[province->terrain],
             province->garrison, province->fort, province->value,
             province_score(province));
}

static void write_list(const int *ids, int count, char *out, size_t cap) {
    char line[MAX_OUTPUT];
    size_t used = snprintf(line, sizeof(line), "LIST %d", count);
    for (int index = 0; index < count; ++index) {
        if (used < sizeof(line)) {
            used += snprintf(line + used, sizeof(line) - used, " %d",
                             ids[index]);
        }
    }
    snprintf(out, cap, "%s", line);
}

void dispatch_query(const GameState *state, char tokens[][MAX_TOKEN],
                    int count, char *out, size_t cap) {
    if (state->n <= 0) {
        snprintf(out, cap, "ERR STATE");
        return;
    }
    if (count != 3) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    uppercase(tokens[1]);
    if (strcmp(tokens[1], "ID") == 0) {
        int pid = 0;
        if (!parse_uint(tokens[2], &pid)) {
            snprintf(out, cap, "ERR ARG");
            return;
        }
        query_id(state, pid, out, cap);
        return;
    }
    if (strcmp(tokens[1], "OWNER") == 0) {
        char owner = owner_name(tokens[2]);
        if (owner == '\0') {
            snprintf(out, cap, "ERR ARG");
            return;
        }
        int ids[MAX_PROV];
        int found = 0;
        for (int index = 0; index < state->n; ++index) {
            if (state->provinces[index].owner == owner) {
                ids[found] = state->provinces[index].pid;
                found += 1;
            }
        }
        write_list(ids, found, out, cap);
        return;
    }
    if (strcmp(tokens[1], "TERRAIN") == 0) {
        int terrain = terrain_index(tokens[2]);
        if (terrain < 0) {
            snprintf(out, cap, "ERR ARG");
            return;
        }
        int ids[MAX_PROV];
        int found = 0;
        for (int index = 0; index < state->n; ++index) {
            if (state->provinces[index].terrain == terrain) {
                ids[found] = state->provinces[index].pid;
                found += 1;
            }
        }
        write_list(ids, found, out, cap);
        return;
    }
    snprintf(out, cap, "ERR SYNTAX");
}
