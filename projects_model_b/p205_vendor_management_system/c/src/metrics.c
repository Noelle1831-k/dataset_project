#include "common.h"

typedef struct {
    char key[40];
    int64_t n;
    int64_t spend;
    int64_t perf_total;
} GroupAcc;

static int met_cmp_int(const void *a, const void *b) {
    int64_t left = *(const int64_t *)a;
    int64_t right = *(const int64_t *)b;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

int64_t met_mean(const int64_t *values, int count) {
    int64_t total = 0;
    int index;
    if (count == 0) {
        return 0;
    }
    for (index = 0; index < count; index += 1) {
        total += values[index];
    }
    return total / (int64_t)count;
}

int64_t met_median(const int64_t *values, int count) {
    int64_t *data;
    int64_t result;
    int mid;
    if (count == 0) {
        return 0;
    }
    data = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (data == NULL) {
        return 0;
    }
    memcpy(data, values, sizeof(int64_t) * (size_t)count);
    qsort(data, (size_t)count, sizeof(int64_t), met_cmp_int);
    mid = count / 2;
    if (count % 2 == 1) {
        result = data[mid];
    } else {
        result = (data[mid - 1] + data[mid]) / 2;
    }
    free(data);
    return result;
}

int64_t met_percentile(const int64_t *values, int count, int pct) {
    int64_t *data;
    int index;
    int64_t result;
    if (count == 0) {
        return 0;
    }
    data = (int64_t *)malloc(sizeof(int64_t) * (size_t)count);
    if (data == NULL) {
        return 0;
    }
    memcpy(data, values, sizeof(int64_t) * (size_t)count);
    qsort(data, (size_t)count, sizeof(int64_t), met_cmp_int);
    index = (int)(((int64_t)(count - 1) * (int64_t)pct) / 100);
    result = data[index];
    free(data);
    return result;
}

static void met_group_key(const Vendor *vendor, const char *group, char *out, size_t cap) {
    if (strcmp(group, "status") == 0) {
        (void)snprintf(out, cap, "%s", vendor->status);
    } else if (strcmp(group, "tier") == 0) {
        (void)snprintf(out, cap, "T%d", vendor->tier);
    } else {
        (void)snprintf(out, cap, "%s", vendor->category);
    }
}

static bool met_group_known(const char *group) {
    return strcmp(group, "status") == 0 || strcmp(group, "tier") == 0
        || strcmp(group, "category") == 0 || strcmp(group, "none") == 0;
}

static int met_cmp_groups(const void *a, const void *b) {
    const GroupAcc *left = (const GroupAcc *)a;
    const GroupAcc *right = (const GroupAcc *)b;
    if (left->n != right->n) {
        return left->n > right->n ? -1 : 1;
    }
    return strcmp(left->key, right->key);
}

void met_report(Registry *reg, Journal *jrn, const Token *tok) {
    static const char *const options[] = {"group", "top"};
    const char *group;
    const char *top_text;
    int64_t top = 0;
    int total;
    int index;
    int inner;
    Vendor **rows;
    int64_t *perf_values;
    int64_t *risk_values;
    GroupAcc *groups;
    int group_count = 0;
    int64_t active;
    int64_t probation;
    int64_t suspended;
    int64_t spend_total;
    if (tok->pos_count != 0) {
        ops_fail("SYNTAX", "report takes options only");
        return;
    }
    for (index = 0; index < tok->kv_count; index += 1) {
        bool known = false;
        for (inner = 0; inner < 2; inner += 1) {
            if (strcmp(tok->kv[index].key, options[inner]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            ops_failf("ARG", "unknown option %s", tok->kv[index].key);
            return;
        }
    }
    group = tok_kv(tok, "group");
    if (group == NULL) {
        group = "none";
    }
    if (!met_group_known(group)) {
        ops_failf("ARG", "unknown group %s", group);
        return;
    }
    top_text = tok_kv(tok, "top");
    if (top_text != NULL) {
        if (!lex_decode_int(top_text, 1, 100, &top)) {
            ops_fail("RANGE", "top out of range");
            return;
        }
    }
    if (reg_count(reg) == 0) {
        ops_fail("EMPTY", "no vendors registered");
        return;
    }
    total = reg_count(reg);
    rows = (Vendor **)malloc(sizeof(Vendor *) * (size_t)total);
    perf_values = (int64_t *)malloc(sizeof(int64_t) * (size_t)total);
    risk_values = (int64_t *)malloc(sizeof(int64_t) * (size_t)total);
    if (rows == NULL || perf_values == NULL || risk_values == NULL) {
        free(rows);
        free(perf_values);
        free(risk_values);
        ops_fail("INTERNAL", "engine failure");
        return;
    }
    total = reg_ordered(reg, rows, total);
    for (index = 0; index < total; index += 1) {
        perf_values[index] = dom_perf(rows[index]);
        risk_values[index] = dom_risk(rows[index]);
    }
    active = reg_status_count(reg, DOM_STATUS_ACTIVE);
    probation = reg_status_count(reg, DOM_STATUS_PROBATION);
    suspended = reg_status_count(reg, DOM_STATUS_SUSPENDED);
    spend_total = reg_spend_total(reg);
    printf("OK REPORT vendors=%d spend_total=%" PRId64 " perf_mean=%" PRId64
           " perf_median=%" PRId64 " perf_p90=%" PRId64 " risk_mean=%" PRId64
           " active=%" PRId64 " probation=%" PRId64 " suspended=%" PRId64 "\n",
           total, spend_total, met_mean(perf_values, total), met_median(perf_values, total),
           met_percentile(perf_values, total, 90), met_mean(risk_values, total), active,
           probation, suspended);
    printf("JOURNAL pushed=%" PRId64 " depth=%d rollbacks=%" PRId64 " last=%s\n",
           jrn->pushed, jrn_depth(jrn), jrn->rollbacks, jrn_last_tag(jrn));
    if (strcmp(group, "none") != 0) {
        groups = (GroupAcc *)malloc(sizeof(GroupAcc) * (size_t)total);
        if (groups == NULL) {
            free(rows);
            free(perf_values);
            free(risk_values);
            return;
        }
        for (index = 0; index < total; index += 1) {
            char key[40];
            int slot = -1;
            met_group_key(rows[index], group, key, sizeof(key));
            for (inner = 0; inner < group_count; inner += 1) {
                if (strcmp(groups[inner].key, key) == 0) {
                    slot = inner;
                    break;
                }
            }
            if (slot < 0) {
                slot = group_count;
                (void)snprintf(groups[slot].key, sizeof(groups[slot].key), "%s", key);
                groups[slot].n = 0;
                groups[slot].spend = 0;
                groups[slot].perf_total = 0;
                group_count += 1;
            }
            groups[slot].n += 1;
            groups[slot].spend += rows[index]->spend;
            groups[slot].perf_total += dom_perf(rows[index]);
        }
        qsort(groups, (size_t)group_count, sizeof(GroupAcc), met_cmp_groups);
        if (top > 0 && group_count > (int)top) {
            group_count = (int)top;
        }
        for (index = 0; index < group_count; index += 1) {
            int64_t group_mean = groups[index].n == 0
                                     ? 0
                                     : groups[index].perf_total / groups[index].n;
            printf("G key=%s n=%" PRId64 " spend=%" PRId64 " perf_mean=%" PRId64 "\n",
                   groups[index].key, groups[index].n, groups[index].spend, group_mean);
        }
        free(groups);
    }
    free(rows);
    free(perf_values);
    free(risk_values);
}
