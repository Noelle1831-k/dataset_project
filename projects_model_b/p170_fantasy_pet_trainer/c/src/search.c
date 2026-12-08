#include "common.h"

int64_t srch_stat_value(const Pet *pet, int stat) {
    if (stat == 0) return pet->power;
    if (stat == 1) return pet->speed;
    if (stat == 2) return pet->bond;
    return dom_total(pet);
}

int srch_rank_compare(const void *left, const void *right) {
    const Pet *a = (const Pet *)left;
    const Pet *b = (const Pet *)right;
    int64_t total_a = dom_total(a);
    int64_t total_b = dom_total(b);
    if (total_a != total_b) {
        return total_a > total_b ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

static bool text_equal(const char *left, const char *right) {
    while (*left != '\0' && *right != '\0') {
        if (tolower((unsigned char)*left) != tolower((unsigned char)*right)) {
            return false;
        }
        left++;
        right++;
    }
    return *left == '\0' && *right == '\0';
}

static int stat_code(const char *raw) {
    if (text_equal(raw, "power")) return 0;
    if (text_equal(raw, "speed")) return 1;
    if (text_equal(raw, "bond")) return 2;
    if (text_equal(raw, "total")) return 3;
    return -1;
}

static bool predicate(int64_t value, const char *op, int64_t threshold) {
    if (text_equal(op, "eq")) return value == threshold;
    if (text_equal(op, "ge")) return value >= threshold;
    if (text_equal(op, "le")) return value <= threshold;
    if (text_equal(op, "gt")) return value > threshold;
    if (text_equal(op, "lt")) return value < threshold;
    return false;
}

static bool valid_op(const char *op) {
    return text_equal(op, "eq") || text_equal(op, "ge") || text_equal(op, "le") ||
           text_equal(op, "gt") || text_equal(op, "lt");
}

void srch_filter(const Registry *reg, const ParsedLine *line, char *out) {
    if (line->count != 5) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    int species = -1;
    if (!text_equal(line->tokens[1], "all")) {
        species = dom_species(line->tokens[1]);
        if (species < 0) {
            strcpy(out, "ERR SPECIES");
            return;
        }
    }
    int stat = stat_code(line->tokens[2]);
    if (stat < 0 || !valid_op(line->tokens[3])) {
        strcpy(out, "ERR RANGE");
        return;
    }
    int64_t threshold = 0;
    if (!lex_i64(line->tokens[4], &threshold)) {
        strcpy(out, "ERR NUMBER");
        return;
    }
    if (threshold < 0 || threshold > 30000) {
        strcpy(out, "ERR RANGE");
        return;
    }
    Pet chosen[REGISTRY_CAP];
    int chosen_count = 0;
    for (int index = 0; index < reg->count; index++) {
        const Pet *pet = &reg->pets[index];
        if (species >= 0 && pet->species != species) continue;
        if (!predicate(srch_stat_value(pet, stat), line->tokens[3], threshold)) continue;
        chosen[chosen_count++] = *pet;
    }
    qsort(chosen, (size_t)chosen_count, sizeof(Pet), srch_rank_compare);
    size_t used = (size_t)snprintf(out, OUTPUT_CAP, "OK FILTER count=%d ids=",
                                   chosen_count);
    if (chosen_count == 0) {
        snprintf(out + used, OUTPUT_CAP - used, "-");
        return;
    }
    for (int index = 0; index < chosen_count; index++) {
        used += (size_t)snprintf(out + used, OUTPUT_CAP - used, "%s%s",
                                 index == 0 ? "" : ",", chosen[index].id);
    }
}

void srch_leaderboard(const Registry *reg, const ParsedLine *line, char *out) {
    if (line->count != 2) {
        strcpy(out, "ERR SYNTAX");
        return;
    }
    int64_t limit = 0;
    if (!lex_i64(line->tokens[1], &limit)) {
        strcpy(out, "ERR NUMBER");
        return;
    }
    if (limit < 1 || limit > 1000) {
        strcpy(out, "ERR RANGE");
        return;
    }
    Pet chosen[REGISTRY_CAP];
    int chosen_count = reg->count;
    for (int index = 0; index < chosen_count; index++) {
        chosen[index] = reg->pets[index];
    }
    qsort(chosen, (size_t)chosen_count, sizeof(Pet), srch_rank_compare);
    int take = chosen_count;
    if ((int64_t)take > limit) take = (int)limit;
    size_t used = (size_t)snprintf(out, OUTPUT_CAP, "OK LEADERBOARD count=%d entries=",
                                   take);
    if (take == 0) {
        snprintf(out + used, OUTPUT_CAP - used, "-");
        return;
    }
    for (int index = 0; index < take; index++) {
        used += (size_t)snprintf(out + used, OUTPUT_CAP - used, "%s%s:%" PRId64,
                                 index == 0 ? "" : ",", chosen[index].id,
                                 dom_total(&chosen[index]));
    }
}
