#include "common.h"

bool dom_valid_side(const char *side) {
    return side != NULL && (strcmp(side, "blue") == 0 || strcmp(side, "red") == 0);
}

bool dom_valid_kind(const char *kind) {
    return kind != NULL && (strcmp(kind, "infantry") == 0 ||
                            strcmp(kind, "cavalry") == 0 ||
                            strcmp(kind, "artillery") == 0);
}

bool dom_valid_status(const char *status) {
    return status != NULL && (strcmp(status, "active") == 0 ||
                              strcmp(status, "dead") == 0);
}

int dom_move_limit(const char *kind) {
    if (kind != NULL && strcmp(kind, "cavalry") == 0) {
        return 4;
    }
    if (kind != NULL && strcmp(kind, "infantry") == 0) {
        return 2;
    }
    if (kind != NULL && strcmp(kind, "artillery") == 0) {
        return 1;
    }
    return 0;
}

int dom_manhattan(int ax, int ay, int bx, int by) {
    int dx = ax - bx;
    int dy = ay - by;
    return (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy);
}

int dom_damage(const Unit *attacker, int distance) {
    int raw = attacker->atk - distance;
    return raw > 1 ? raw : 1;
}

static bool valid_identifier(const char *id) {
    size_t length = strlen(id);
    if (length == 0 || length > 20) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = id[index];
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
              (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

StatusCode dom_build_unit(const Parsed *parsed, Unit *out) {
    static const char *allowed[] = {
        "id", "side", "kind", "x", "y", "hp", "atk", "range"
    };
    if (!lex_only(parsed, allowed, 8)) {
        return ST_SYNTAX;
    }
    for (int index = 0; index < 8; ++index) {
        if (!lex_has(parsed, allowed[index])) {
            return ST_SYNTAX;
        }
    }
    const char *id = lex_get(parsed, "id");
    if (!valid_identifier(id)) {
        return ST_BAD_ARG;
    }
    const char *side = lex_get(parsed, "side");
    const char *kind = lex_get(parsed, "kind");
    if (!dom_valid_side(side) || !dom_valid_kind(kind)) {
        return ST_BAD_ARG;
    }
    int numeric[5] = {0, 0, 0, 0, 0};
    if (lex_int(parsed, "x", &numeric[0], true, 0, -100000, 100000) != ST_OK ||
        lex_int(parsed, "y", &numeric[1], true, 0, -100000, 100000) != ST_OK ||
        lex_int(parsed, "hp", &numeric[2], true, 0, 1, 999) != ST_OK ||
        lex_int(parsed, "atk", &numeric[3], true, 0, 1, 999) != ST_OK ||
        lex_int(parsed, "range", &numeric[4], true, 0, 1, 20) != ST_OK) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    strcpy(out->side, side);
    strcpy(out->kind, kind);
    out->x = numeric[0];
    out->y = numeric[1];
    out->hp = numeric[2];
    out->atk = numeric[3];
    out->range = numeric[4];
    strcpy(out->status, "active");
    return ST_OK;
}

void dom_render(const Unit *unit, char *out, size_t cap) {
    snprintf(out, cap,
             "UNIT id=%s side=%s kind=%s x=%d y=%d hp=%d atk=%d range=%d status=%s",
             unit->id, unit->side, unit->kind, unit->x, unit->y,
             unit->hp, unit->atk, unit->range, unit->status);
}
