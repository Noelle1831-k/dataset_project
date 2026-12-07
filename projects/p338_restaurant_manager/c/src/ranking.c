#include "app.h"

static void sort_entries(Entry *entries, int count) {
    int i;
    for (i = 1; i < count; i += 1) {
        Entry key = entries[i];
        int j = i - 1;
        while (j >= 0) {
            bool swap = entries[j].net < key.net;
            if (!swap && entries[j].net == key.net && strcmp(entries[j].name, key.name) > 0) {
                swap = true;
            }
            if (!swap) {
                break;
            }
            entries[j + 1] = entries[j];
            j -= 1;
        }
        entries[j + 1] = key;
    }
}

void cmd_rank(const State *state, char **args, int argc, char *out) {
    if (argc != 1) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    int k = 0;
    if (!parse_int(args[0], &k)) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    if (k < 1 || k > MAX_DISHES) {
        strcpy(out, "ERR ARG");
        return;
    }
    Entry entries[MAX_DISHES];
    int count = collect_entries(state, entries, MAX_DISHES);
    sort_entries(entries, count);
    int limit = k < count ? k : count;
    if (limit == 0) {
        strcpy(out, "EMPTY");
        return;
    }
    int pos;
    for (pos = 1; pos <= limit; pos += 1) {
        const char *lead = pos == 1 ? "" : "\n";
        buf_printf(out, OUT_CAP, "%sRANK %d %s %d %d", lead, pos, entries[pos - 1].name, entries[pos - 1].net, entries[pos - 1].plates);
    }
}
