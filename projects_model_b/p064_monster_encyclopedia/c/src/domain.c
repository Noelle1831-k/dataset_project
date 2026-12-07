#include "common.h"

static const char *ELEMENTS[] = {"fire", "water", "earth", "air", "dark", "light"};

const char *dom_tier(int64_t reward) {
    if (reward >= 50) return "boss";
    return reward >= 20 ? "elite" : "normal";
}

static bool valid_element(const char *element) {
    for (int i = 0; i < 6; ++i) {
        if (strcmp(ELEMENTS[i], element) == 0) return true;
    }
    return false;
}

static bool valid_number(const char *text, int64_t low, int64_t high, int64_t *out) {
    int64_t value = 0;
    if (lex_decode_int(text, &value) != ST_OK) return false;
    if (value < low || value > high) return false;
    *out = value;
    return true;
}

StatusCode dom_build(const Parsed *parsed, Monster *out) {
    const char *keys[] = {"id", "name", "element", "hp", "atk", "def", "reward"};
    if (!lex_exact(parsed, keys, 7)) return ST_BAD_ARG;
    memset(out, 0, sizeof(*out));
    if (!valid_number(lex_get(parsed, "id"), 1, 9999, &out->id)) return ST_BAD_ARG;
    const char *name = lex_get(parsed, "name");
    size_t name_len = strlen(name);
    if (name_len < 1 || name_len > 24 || strchr(name, '=') != NULL) return ST_BAD_ARG;
    memcpy(out->name, name, name_len + 1);
    const char *element = lex_get(parsed, "element");
    if (!valid_element(element)) return ST_BAD_ARG;
    memcpy(out->element, element, strlen(element) + 1);
    if (!valid_number(lex_get(parsed, "hp"), 1, 9999, &out->hp)) return ST_BAD_ARG;
    if (!valid_number(lex_get(parsed, "atk"), 0, 999, &out->atk)) return ST_BAD_ARG;
    if (!valid_number(lex_get(parsed, "def"), 0, 999, &out->defense)) return ST_BAD_ARG;
    if (!valid_number(lex_get(parsed, "reward"), 0, 999, &out->reward)) return ST_BAD_ARG;
    out->defeated = 0;
    return ST_OK;
}

void dom_line(const Monster *monster, char *out, size_t cap) {
    snprintf(out, cap, "MONSTER id=%" PRId64 " name=%s element=%s hp=%" PRId64
             " atk=%" PRId64 " def=%" PRId64 " reward=%" PRId64 " tier=%s defeated=%d",
             monster->id, monster->name, monster->element, monster->hp,
             monster->atk, monster->defense, monster->reward,
             dom_tier(monster->reward), monster->defeated);
}
