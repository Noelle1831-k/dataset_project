#include "common.h"

static void set_error(char *out, const char *code) {
    strcpy(out, code);
}

static bool decode_arg(const char *raw, int64_t low, int64_t high,
                       int64_t *value, char *out) {
    if (!lex_i64(raw, value)) {
        set_error(out, "ERR NUMBER");
        return false;
    }
    if (*value < low || *value > high) {
        set_error(out, "ERR RANGE");
        return false;
    }
    return true;
}

void ops_init(Ops *ops, Registry *reg, Journal *journal) {
    ops->registry = reg;
    ops->journal = journal;
}

void ops_register(Ops *ops, const ParsedLine *line, char *out) {
    if (line->count != 6) {
        set_error(out, "ERR SYNTAX");
        return;
    }
    const char *id = line->tokens[1];
    if (!lex_valid_id(id)) {
        set_error(out, "ERR ID");
        return;
    }
    int species = dom_species(line->tokens[2]);
    if (species < 0) {
        set_error(out, "ERR SPECIES");
        return;
    }
    int64_t power = 0;
    int64_t speed = 0;
    int64_t bond = 0;
    if (!decode_arg(line->tokens[3], 0, MAX_STAT, &power, out)) return;
    if (!decode_arg(line->tokens[4], 0, MAX_STAT, &speed, out)) return;
    if (!decode_arg(line->tokens[5], 0, MAX_STAT, &bond, out)) return;
    if (reg_find(ops->registry, id) != NULL) {
        set_error(out, "ERR DUPLICATE");
        return;
    }
    if (reg_count(ops->registry) >= REGISTRY_CAP) {
        set_error(out, "ERR RANGE");
        return;
    }
    Pet pet;
    strcpy(pet.id, id);
    pet.species = species;
    pet.power = power;
    pet.speed = speed;
    pet.bond = bond;
    jrn_record(ops->journal, ops->registry);
    reg_add(ops->registry, &pet);
    snprintf(out, OUTPUT_CAP, "OK REGISTER %s total=%" PRId64, id, dom_total(&pet));
}

void ops_train(Ops *ops, const ParsedLine *line, char *out) {
    if (line->count != 4) {
        set_error(out, "ERR SYNTAX");
        return;
    }
    const char *id = line->tokens[1];
    if (!lex_valid_id(id)) {
        set_error(out, "ERR ID");
        return;
    }
    int skill = dom_skill(line->tokens[2]);
    if (skill < 0) {
        set_error(out, "ERR SKILL");
        return;
    }
    int64_t amount = 0;
    if (!decode_arg(line->tokens[3], 1, MAX_TRAIN, &amount, out)) return;
    Pet *pet = reg_find(ops->registry, id);
    if (pet == NULL) {
        set_error(out, "ERR NOT_FOUND");
        return;
    }
    int64_t old_value = dom_skill_value(pet, skill);
    int64_t new_value = dom_clamp(old_value + amount);
    Pet updated;
    dom_with_skill(pet, skill, new_value, &updated);
    jrn_record(ops->journal, ops->registry);
    reg_replace(ops->registry, &updated);
    snprintf(out, OUTPUT_CAP, "OK TRAIN %s %s=%" PRId64,
             id, dom_skill_name(skill), new_value);
    if (old_value < MILESTONE && new_value >= MILESTONE) {
        strcat(out, " MILESTONE");
    }
}

void ops_remove(Ops *ops, const ParsedLine *line, char *out) {
    if (line->count != 2) {
        set_error(out, "ERR SYNTAX");
        return;
    }
    const char *id = line->tokens[1];
    if (!lex_valid_id(id)) {
        set_error(out, "ERR ID");
        return;
    }
    if (reg_find(ops->registry, id) == NULL) {
        set_error(out, "ERR NOT_FOUND");
        return;
    }
    jrn_record(ops->journal, ops->registry);
    reg_remove(ops->registry, id);
    snprintf(out, OUTPUT_CAP, "OK REMOVE %s", id);
}

void ops_rollback(Ops *ops, const ParsedLine *line, char *out) {
    if (line->count != 2) {
        set_error(out, "ERR SYNTAX");
        return;
    }
    int64_t steps = 0;
    if (!decode_arg(line->tokens[1], 1, HISTORY_CAP, &steps, out)) return;
    if (!jrn_can_rollback(ops->journal, (int)steps)) {
        set_error(out, "ERR NO_HISTORY");
        return;
    }
    jrn_rollback(ops->journal, ops->registry, (int)steps);
    snprintf(out, OUTPUT_CAP, "OK ROLLBACK %" PRId64 " count=%d",
             steps, reg_count(ops->registry));
}
