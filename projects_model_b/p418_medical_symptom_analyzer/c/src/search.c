#include "common.h"

typedef struct {
    Condition cond;
    int score;
    int matched;
} Candidate;

static StatusCode srch_fail(FILE *out, StatusCode code) {
    const char *text = "SYNTAX";
    if (code == ST_VALUE) text = "VALUE";
    else if (code == ST_BAD_ARG) text = "BAD_ARG";
    else if (code == ST_BAD_RANGE) text = "BAD_RANGE";
    fprintf(out, "ERR %s\n", text);
    return code;
}

static bool srch_in_query(char query[][P418_MAX_SYM_LEN], int nquery, const char *sym) {
    int i;
    for (i = 0; i < nquery; i++) {
        if (strcmp(query[i], sym) == 0) return true;
    }
    return false;
}

static int srch_candidate_cmp(const Candidate *left, const Candidate *right) {
    if (left->score != right->score) return left->score > right->score ? -1 : 1;
    if (left->cond.acuity != right->cond.acuity) {
        return left->cond.acuity > right->cond.acuity ? -1 : 1;
    }
    if (left->cond.weight != right->cond.weight) {
        return left->cond.weight > right->cond.weight ? -1 : 1;
    }
    return strcmp(left->cond.id, right->cond.id);
}

static int srch_row_cmp(const Condition *left, const Condition *right, const char *order) {
    if (strcmp(order, "acuity_desc") == 0) {
        if (left->acuity != right->acuity) return left->acuity > right->acuity ? -1 : 1;
        if (left->weight != right->weight) return left->weight > right->weight ? -1 : 1;
    } else if (strcmp(order, "acuity_asc") == 0) {
        if (left->acuity != right->acuity) return left->acuity < right->acuity ? -1 : 1;
        if (left->weight != right->weight) return left->weight > right->weight ? -1 : 1;
    } else if (strcmp(order, "weight_desc") == 0) {
        if (left->weight != right->weight) return left->weight > right->weight ? -1 : 1;
        if (left->acuity != right->acuity) return left->acuity > right->acuity ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

StatusCode srch_analyze(Registry *reg, char *args[], int nargs, FILE *out) {
    char query[P418_MAX_SYMS][P418_MAX_SYM_LEN];
    int nquery = 0;
    Candidate scored[P418_MAX_RECORDS];
    int count = 0;
    int i;
    int j;
    int total = 0;
    const char *best = "NONE";
    if (nargs != 1) return srch_fail(out, ST_SYNTAX);
    if (!lex_decode_symptoms(args[0], query, &nquery)) return srch_fail(out, ST_SYNTAX);
    for (i = 0; i < reg->n; i++) {
        const Condition *cond = reg_cat(reg, i);
        int matched = 0;
        for (j = 0; j < cond->nsyms; j++) {
            if (srch_in_query(query, nquery, cond->syms[j])) matched++;
        }
        if (matched == 0) continue;
        scored[count].cond = *cond;
        scored[count].matched = matched;
        scored[count].score = ((matched * 10000) / cond->nsyms * 3 +
                               (matched * 10000) / nquery * 2) / 5;
        count++;
    }
    for (i = 1; i < count; i++) {
        Candidate tmp = scored[i];
        j = i - 1;
        while (j >= 0 && srch_candidate_cmp(&scored[j], &tmp) > 0) {
            scored[j + 1] = scored[j];
            j--;
        }
        scored[j + 1] = tmp;
    }
    for (i = 0; i < count; i++) {
        total += scored[i].score;
        if (i < 5) {
            fprintf(out, "DIAG %s %s score=%d matched=%d acuity=%d weight=%d band=%s\n",
                    scored[i].cond.id, scored[i].cond.name, scored[i].score,
                    scored[i].matched, scored[i].cond.acuity, scored[i].cond.weight,
                    dom_condition_band(&scored[i].cond));
        }
        if (strcmp(best, "NONE") == 0) best = scored[i].cond.id;
    }
    fprintf(out, "SUMMARY candidates=%d best=%s mean_score=%d\n",
            count, best, count > 0 ? total / count : 0);
    return ST_OK;
}

StatusCode srch_filter(Registry *reg, char *args[], int nargs, FILE *out) {
    int64_t low = 0;
    int64_t high = 0;
    const char *symptom;
    const char *order;
    Condition rows[P418_MAX_RECORDS];
    int count = 0;
    int i;
    int j;
    if (nargs != 4) return srch_fail(out, ST_SYNTAX);
    if (!lex_decode_bound(args[0], 0, 100, &low) ||
        !lex_decode_bound(args[1], 0, 100, &high)) {
        return srch_fail(out, ST_VALUE);
    }
    if (low > high) return srch_fail(out, ST_BAD_RANGE);
    symptom = args[2];
    if (strcmp(symptom, "*") != 0 && !lex_valid_symptom(symptom)) {
        return srch_fail(out, ST_SYNTAX);
    }
    order = args[3];
    if (strcmp(order, "acuity_desc") != 0 && strcmp(order, "acuity_asc") != 0 &&
        strcmp(order, "weight_desc") != 0 && strcmp(order, "id_asc") != 0) {
        return srch_fail(out, ST_BAD_ARG);
    }
    for (i = 0; i < reg->n; i++) {
        const Condition *cond = reg_cat(reg, i);
        if (cond->acuity < (int)low || cond->acuity > (int)high) continue;
        if (strcmp(symptom, "*") != 0 && !dom_has_symptom(cond, symptom)) continue;
        rows[count] = *cond;
        count++;
    }
    for (i = 1; i < count; i++) {
        Condition tmp = rows[i];
        j = i - 1;
        while (j >= 0 && srch_row_cmp(&rows[j], &tmp, order) > 0) {
            rows[j + 1] = rows[j];
            j--;
        }
        rows[j + 1] = tmp;
    }
    fprintf(out, "FILTER count=%d lo=%" PRId64 " hi=%" PRId64 " sym=%s order=%s\n",
            count, low, high, symptom, order);
    for (i = 0; i < count; i++) {
        fprintf(out, "ROW %s %s acuity=%d weight=%d syms=%d risk=%d\n",
                rows[i].id, rows[i].name, rows[i].acuity, rows[i].weight,
                rows[i].nsyms, dom_condition_risk(&rows[i]));
    }
    return ST_OK;
}
