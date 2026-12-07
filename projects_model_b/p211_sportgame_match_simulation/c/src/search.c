#include "common.h"

SrchTotals srch_totals(const DomMatch *match) {
    SrchTotals totals;
    totals.goals = match->stats[0].goals + match->stats[1].goals;
    totals.shots = match->stats[0].shots + match->stats[1].shots;
    {
        int64_t passes = match->stats[0].passes + match->stats[1].passes;
        int64_t completed =
            match->stats[0].completed + match->stats[1].completed;
        totals.acc = passes == 0 ? 0 : completed * 10000 / passes;
    }
    totals.pts = match->score[0] + match->score[1];
    return totals;
}

bool srch_parse_sort(const char *text, SortKey *out) {
    if (text == NULL) {
        return false;
    }
    if (strcmp(text, "pts") == 0) {
        *out = SORT_PTS;
    } else if (strcmp(text, "goals") == 0) {
        *out = SORT_GOALS;
    } else if (strcmp(text, "shots") == 0) {
        *out = SORT_SHOTS;
    } else if (strcmp(text, "acc") == 0) {
        *out = SORT_ACC;
    } else {
        return false;
    }
    return true;
}

static int64_t sort_value(const SrchTotals *totals, SortKey key) {
    if (key == SORT_GOALS) {
        return totals->goals;
    }
    if (key == SORT_SHOTS) {
        return totals->shots;
    }
    if (key == SORT_ACC) {
        return totals->acc;
    }
    return totals->pts;
}

static bool comes_before(const DomMatch *left, const DomMatch *right,
                         SortKey key) {
    SrchTotals a = srch_totals(left);
    SrchTotals b = srch_totals(right);
    int64_t a_value = sort_value(&a, key);
    int64_t b_value = sort_value(&b, key);
    if (a_value != b_value) {
        return a_value > b_value;
    }
    if (a.goals != b.goals) {
        return a.goals > b.goals;
    }
    return strcmp(left->mid, right->mid) < 0;
}

int srch_rank(DomMatch **items, int count, SortKey key, int limit,
              DomMatch **out, int capacity) {
    int index;
    int chosen;
    for (index = 0; index < count; ++index) {
        int probe;
        for (probe = index + 1; probe < count; ++probe) {
            if (comes_before(items[probe], items[index], key)) {
                DomMatch *swap = items[index];
                items[index] = items[probe];
                items[probe] = swap;
            }
        }
    }
    chosen = count;
    if (chosen > limit) {
        chosen = limit;
    }
    if (chosen > capacity) {
        chosen = capacity;
    }
    for (index = 0; index < chosen; ++index) {
        out[index] = items[index];
    }
    return chosen;
}

void srch_leaderboard(DomMatch **items, int count, SortKey key, int limit,
                      OutBuf *out) {
    DomMatch *chosen[128];
    int picked = srch_rank(items, count, key, limit, chosen, 128);
    const char *label = key == SORT_GOALS ? "goals"
                      : key == SORT_SHOTS ? "shots"
                      : key == SORT_ACC ? "acc" : "pts";
    int index;
    {
        char header[MAX_OUT_TEXT];
        snprintf(header, sizeof(header), "LEADERBOARD n=%d sort=%s",
                 picked, label);
        out_add_line(out, header);
    }
    for (index = 0; index < picked; ++index) {
        SrchTotals totals = srch_totals(chosen[index]);
        char line[MAX_OUT_TEXT];
        snprintf(line, sizeof(line),
                 "RANK %d %s pts=%" PRId64 " goals=%" PRId64
                 " shots=%" PRId64 " acc=%" PRId64,
                 index + 1, chosen[index]->mid, totals.pts, totals.goals,
                 totals.shots, totals.acc);
        out_add_line(out, line);
    }
}
