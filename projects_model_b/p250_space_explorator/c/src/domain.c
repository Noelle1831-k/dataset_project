#include "common.h"

char dom_tier(int64_t hazard) {
    if (hazard >= 75) {
        return 'A';
    }
    if (hazard >= 40) {
        return 'B';
    }
    if (hazard >= 15) {
        return 'C';
    }
    return 'D';
}

int64_t dom_score(const Body *body) {
    int64_t orbit_part = body->orbit / 100;
    if (orbit_part > 1000) {
        orbit_part = 1000;
    }
    return body->hazard * 100 + body->mass / 1000 + orbit_part;
}

void dom_row(const Body *body, char *buf, size_t size) {
    snprintf(buf, size, "ROW %s %s %" PRId64 " %" PRId64 " %" PRId64,
             body->id, body->kind, body->orbit, body->mass, body->hazard);
}

void dom_line(const Body *body, char *buf, size_t size) {
    snprintf(buf, size, "BODY %s %s %" PRId64 " %" PRId64 " %" PRId64 " %c",
             body->id, body->kind, body->orbit, body->mass, body->hazard,
             dom_tier(body->hazard));
}

bool dom_build_body(const Tokens *tok, Body *out, const char **err) {
    Body body;
    int64_t value = 0;
    if (tok->argc != 6) {
        *err = "ERR SYNTAX";
        return false;
    }
    if (!lex_id(tok->args[0], body.id, err)) {
        return false;
    }
    if (!lex_name(tok->args[1], body.name, err)) {
        return false;
    }
    if (!lex_kind(tok->args[2], body.kind, err)) {
        return false;
    }
    if (!lex_int(tok->args[3], 0, 100000, &value, err)) {
        return false;
    }
    body.orbit = value;
    if (!lex_int(tok->args[4], 1, 1000000, &value, err)) {
        return false;
    }
    body.mass = value;
    if (!lex_int(tok->args[5], 0, 100, &value, err)) {
        return false;
    }
    body.hazard = value;
    *out = body;
    return true;
}

bool dom_field(const char *field, const char **err) {
    if (strcmp(field, "name") == 0 || strcmp(field, "kind") == 0 ||
        strcmp(field, "orbit") == 0 || strcmp(field, "mass") == 0 ||
        strcmp(field, "hazard") == 0) {
        return true;
    }
    *err = "ERR BAD_FIELD";
    return false;
}

bool dom_field_value(const char *field, const char *raw, char *text, int64_t *num,
                     bool *is_text, const char **err) {
    if (strcmp(field, "name") == 0) {
        *is_text = true;
        return lex_name(raw, text, err);
    }
    if (strcmp(field, "kind") == 0) {
        *is_text = true;
        return lex_kind(raw, text, err);
    }
    *is_text = false;
    if (strcmp(field, "orbit") == 0) {
        return lex_int(raw, 0, 100000, num, err);
    }
    if (strcmp(field, "mass") == 0) {
        return lex_int(raw, 1, 1000000, num, err);
    }
    return lex_int(raw, 0, 100, num, err);
}
