#include "common.h"

static bool has_kind(const Patient *patient, const char *kind) {
    for (int i = 0; i < patient->milestone_count; ++i) {
        if (strcmp(patient->milestones[i].kind, kind) == 0) {
            return true;
        }
    }
    return false;
}

bool srch_matches(const Patient *patient, const SearchFilter *filter) {
    if (filter->status != NULL && strcmp(patient->status, filter->status) != 0) {
        return false;
    }
    if (filter->plan != NULL && strcmp(patient->plan, filter->plan) != 0) {
        return false;
    }
    if (filter->has_min && patient_score(patient) < filter->min_score) {
        return false;
    }
    if (filter->kind != NULL && !has_kind(patient, filter->kind)) {
        return false;
    }
    return true;
}

static bool better(const Patient *left, const Patient *right, const char *sort_key) {
    if (strcmp(sort_key, "id") == 0) {
        return strcmp(left->pid, right->pid) < 0;
    }
    if (strcmp(sort_key, "name") == 0) {
        int by_name = strcmp(left->name, right->name);
        if (by_name != 0) {
            return by_name < 0;
        }
        return strcmp(left->pid, right->pid) < 0;
    }
    int64_t left_score = patient_score(left);
    int64_t right_score = patient_score(right);
    if (left_score != right_score) {
        return left_score > right_score;
    }
    return strcmp(left->pid, right->pid) < 0;
}

static void sort_rows(Patient **rows, int count, const char *sort_key) {
    for (int i = 1; i < count; ++i) {
        Patient *held = rows[i];
        int j = i - 1;
        while (j >= 0 && better(held, rows[j], sort_key)) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = held;
    }
}

StatusCode srch_filter(Registry *registry, const SearchFilter *filter, const char *sort_key,
                       int64_t limit, Patient ***out, int *count) {
    *out = NULL;
    *count = 0;
    int total = 0;
    Patient **all = reg_scan(registry, &total);
    if (all == NULL) {
        return ST_OK;
    }
    Patient **rows = malloc(sizeof(Patient *) * (size_t)total);
    if (rows == NULL) {
        free(all);
        return ST_EMPTY;
    }
    int kept = 0;
    for (int i = 0; i < total; ++i) {
        if (srch_matches(all[i], filter)) {
            rows[kept] = all[i];
            kept += 1;
        }
    }
    free(all);
    sort_rows(rows, kept, sort_key);
    if (limit > 0 && limit < kept) {
        kept = (int)limit;
    }
    *out = rows;
    *count = kept;
    return ST_OK;
}

StatusCode srch_leaderboard(Registry *registry, int64_t top_k, Patient ***out, int *count) {
    SearchFilter empty;
    memset(&empty, 0, sizeof(empty));
    StatusCode status = srch_filter(registry, &empty, "score", top_k, out, count);
    if (status != ST_OK) {
        return status;
    }
    return ST_OK;
}
