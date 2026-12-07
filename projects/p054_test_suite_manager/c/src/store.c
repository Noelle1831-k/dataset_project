#include "app.h"

void init_store(Store *st) {
    int idx = 0;
    st->suite_count = 0;
    st->case_count = 0;
    for (idx = 0; idx < MAX_SUITES; ++idx) {
        st->suite_ids[idx][0] = '\0';
        st->budgets[idx] = 0;
    }
}

int find_suite(const Store *st, const char *sid) {
    int idx = 0;
    for (idx = 0; idx < st->suite_count; ++idx) {
        if (strcmp(st->suite_ids[idx], sid) == 0) {
            return idx;
        }
    }
    return -1;
}

int find_case(const Store *st, const char *cid) {
    int idx = 0;
    for (idx = 0; idx < st->case_count; ++idx) {
        if (strcmp(st->cases[idx].cid, cid) == 0) {
            return idx;
        }
    }
    return -1;
}

long long score_of(const CaseItem *item) {
    return (long long)item->priority * 20000 + (long long)(DURATION_MAX - item->duration);
}

const char *add_suite(Store *st, const char *sid, long long budget) {
    if (find_suite(st, sid) >= 0) {
        return "DUP";
    }
    if (st->suite_count >= MAX_SUITES) {
        return "LIMIT";
    }
    strcpy(st->suite_ids[st->suite_count], sid);
    st->budgets[st->suite_count] = budget;
    st->suite_count += 1;
    return NULL;
}

const char *add_case(Store *st, const CaseItem *item) {
    if (find_case(st, item->cid) >= 0) {
        return "DUP";
    }
    if (st->case_count >= MAX_CASES) {
        return "LIMIT";
    }
    st->cases[st->case_count] = *item;
    st->case_count += 1;
    return NULL;
}

long long fold_durations(const Store *st, const char *sid) {
    long long total = 0;
    int idx = 0;
    for (idx = 0; idx < st->case_count; ++idx) {
        if (strcmp(st->cases[idx].suite, sid) == 0) {
            total += (long long)st->cases[idx].duration;
        }
    }
    return total;
}

int drop_suite(Store *st, const char *sid) {
    int removed = 0;
    int idx = 0;
    int at = find_suite(st, sid);
    for (idx = 0; idx < st->case_count; ++idx) {
        if (strcmp(st->cases[idx].suite, sid) == 0) {
            continue;
        }
        st->cases[removed] = st->cases[idx];
        removed += 1;
    }
    st->case_count = removed;
    if (at >= 0) {
        for (idx = at; idx < st->suite_count - 1; ++idx) {
            strcpy(st->suite_ids[idx], st->suite_ids[idx + 1]);
            st->budgets[idx] = st->budgets[idx + 1];
        }
        st->suite_count -= 1;
    }
    return st->case_count;
}
