#include "common.h"

int srch_resolve_members(const Registry *reg, const Party *party, Character *out, int cap) {
    int used = 0;
    for (int i = 0; i < party->member_count && used < cap; ++i) {
        const Character *ch = reg_find_char_const(reg, party->members[i]);
        if (ch == NULL) {
            continue;
        }
        out[used] = *ch;
        ++used;
    }
    return used;
}

int srch_party_entries(const Registry *reg, Entry *out, int cap) {
    int used = 0;
    for (int i = 0; i < reg->party_count && used < cap; ++i) {
        const Party *party = &reg->parties[i];
        if (!party->active) {
            continue;
        }
        Character picked[MAX_MEMBERS];
        int count = srch_resolve_members(reg, party, picked, MAX_MEMBERS);
        if (count == 0) {
            continue;
        }
        out[used] = ops_score(party, picked, count);
        ++used;
    }
    return used;
}

static int srch_cmp(const void *left, const void *right) {
    const Entry *a = (const Entry *)left;
    const Entry *b = (const Entry *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->harmony != b->harmony) {
        return a->harmony > b->harmony ? -1 : 1;
    }
    if (a->roles != b->roles) {
        return a->roles > b->roles ? -1 : 1;
    }
    return strcmp(a->pid, b->pid);
}

void srch_sort_entries(Entry *entries, int count) {
    qsort(entries, (size_t)count, sizeof(Entry), srch_cmp);
}

int srch_leaderboard(const Registry *reg, int64_t limit, Entry *out, int cap) {
    int count = srch_party_entries(reg, out, cap);
    srch_sort_entries(out, count);
    if (count > (int)limit) {
        count = (int)limit;
    }
    return count;
}

bool srch_top_entry(const Registry *reg, Entry *out) {
    Entry entries[MAX_PARTIES];
    int count = srch_party_entries(reg, entries, MAX_PARTIES);
    if (count == 0) {
        return false;
    }
    srch_sort_entries(entries, count);
    *out = entries[0];
    return true;
}
