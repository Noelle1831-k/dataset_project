#include "common.h"

static bool element_ok(const char *element) {
    static const char *elements[] = {"fire", "water", "earth", "air", "dark", "light"};
    for (int i = 0; i < 6; ++i) {
        if (strcmp(elements[i], element) == 0) return true;
    }
    return false;
}

StatusCode ops_register(Registry *reg, const Parsed *parsed) {
    Monster monster;
    if (dom_build(parsed, &monster) != ST_OK) return ST_BAD_ARG;
    if (reg_add(reg, &monster) != ST_OK) {
        printf("ERR DUP id=%" PRId64 "\n", monster.id);
        return ST_DUP;
    }
    printf("OK REGISTER id=%" PRId64 " total=%d\n", monster.id, reg->count);
    return ST_OK;
}

static StatusCode apply_field(Monster *monster, const char *field,
                              const char *raw, char *shown, size_t cap) {
    if (strcmp(field, "name") == 0) {
        size_t len = strlen(raw);
        if (len < 1 || len > 24 || strchr(raw, '=') != NULL) return ST_BAD_ARG;
        memcpy(monster->name, raw, len + 1);
        snprintf(shown, cap, "%s", raw);
        return ST_OK;
    }
    if (strcmp(field, "element") == 0) {
        if (!element_ok(raw)) return ST_BAD_ARG;
        snprintf(monster->element, sizeof(monster->element), "%s", raw);
        snprintf(shown, cap, "%s", raw);
        return ST_OK;
    }
    int64_t value = 0;
    if (lex_decode_int(raw, &value) != ST_OK) return ST_BAD_ARG;
    if (strcmp(field, "hp") == 0) {
        if (value < 1 || value > 9999) return ST_BAD_ARG;
        monster->hp = value;
    } else if (strcmp(field, "atk") == 0) {
        if (value > 999) return ST_BAD_ARG;
        monster->atk = value;
    } else if (strcmp(field, "def") == 0) {
        if (value > 999) return ST_BAD_ARG;
        monster->defense = value;
    } else if (strcmp(field, "reward") == 0) {
        if (value > 999) return ST_BAD_ARG;
        monster->reward = value;
    } else {
        return ST_BAD_ARG;
    }
    snprintf(shown, cap, "%" PRId64, value);
    return ST_OK;
}

StatusCode ops_update(Registry *reg, const Parsed *parsed) {
    const char *keys[] = {"id", "field", "value"};
    if (!lex_exact(parsed, keys, 3)) return ST_BAD_ARG;
    int64_t id = 0;
    if (lex_decode_int(lex_get(parsed, "id"), &id) != ST_OK || id < 1 || id > 9999) return ST_BAD_ARG;
    Monster *monster = reg_find(reg, id);
    if (monster == NULL) {
        printf("ERR NOT_FOUND id=%" PRId64 "\n", id);
        return ST_NOT_FOUND;
    }
    const char *field = lex_get(parsed, "field");
    char shown[32];
    if (apply_field(monster, field, lex_get(parsed, "value"), shown, sizeof(shown)) != ST_OK) {
        return ST_BAD_ARG;
    }
    printf("OK UPDATE id=%" PRId64 " field=%s value=%s\n", id, field, shown);
    return ST_OK;
}

StatusCode ops_defeat(Registry *reg, const Parsed *parsed) {
    const char *keys[] = {"id"};
    if (!lex_exact(parsed, keys, 1)) return ST_BAD_ARG;
    int64_t id = 0;
    if (lex_decode_int(lex_get(parsed, "id"), &id) != ST_OK || id < 1 || id > 9999) return ST_BAD_ARG;
    Monster *monster = reg_find(reg, id);
    if (monster == NULL) {
        printf("ERR NOT_FOUND id=%" PRId64 "\n", id);
        return ST_NOT_FOUND;
    }
    if (monster->defeated) {
        printf("ERR DUP_DEFEAT id=%" PRId64 "\n", id);
        return ST_DUP;
    }
    monster->defeated = 1;
    reg->earned += monster->reward;
    printf("OK DEFEAT id=%" PRId64 " reward=%" PRId64 " defeated=1\n", id, monster->reward);
    return ST_OK;
}
