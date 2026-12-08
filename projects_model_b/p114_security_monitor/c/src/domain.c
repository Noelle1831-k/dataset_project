#include "common.h"

int dom_valid_token(const char *text, size_t limit) {
    size_t length = strlen(text);
    if (length == 0 || length > limit) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        unsigned char value = (unsigned char)text[index];
        if (!(isalnum(value) || text[index] == '_' || text[index] == '-')) {
            return 0;
        }
    }
    return 1;
}

static int dom_valid_ipv4(const char *text) {
    if (strlen(text) > 15) {
        return 0;
    }
    int parts = 0;
    size_t index = 0;
    while (parts < 4) {
        size_t length = 0;
        int value = 0;
        if (text[index] == '\0') {
            return 0;
        }
        while (text[index] >= '0' && text[index] <= '9') {
            if (length == 3 || (length > 0 && text[index - 1] == '0' && length == 1)) {
                return 0;
            }
            value = value * 10 + (text[index] - '0');
            length += 1;
            index += 1;
        }
        if (length == 0 || value > 255) {
            return 0;
        }
        parts += 1;
        if (parts < 4) {
            if (text[index] != '.') {
                return 0;
            }
            index += 1;
        }
    }
    return parts == 4 && text[index] == '\0';
}

StatusCode dom_parse_state(const char *raw, char state[16]) {
    char upper[16];
    if (strlen(raw) >= sizeof(upper)) {
        return ST_BAD_VALUE;
    }
    strcpy(upper, raw);
    for (size_t index = 0; upper[index] != '\0'; index += 1) {
        upper[index] = (char)toupper((unsigned char)upper[index]);
    }
    if (strcmp(upper, "OPEN") != 0 && strcmp(upper, "ACKED") != 0 &&
        strcmp(upper, "SUPPRESSED") != 0) {
        return ST_BAD_VALUE;
    }
    strcpy(state, upper);
    return ST_OK;
}

const char *dom_severity(int64_t risk, const char *state) {
    if (strcmp(state, "SUPPRESSED") == 0 || risk < 750) {
        return "NONE";
    }
    return risk >= 900 ? "CRITICAL" : "HIGH";
}

Node *dom_build_node(const PairList *pairs, Node *node) {
    const char *allowed[] = {"id", "ip", "zone", "kind", "risk"};
    if (lex_require(pairs, allowed, 5, allowed, 5) != ST_OK) {
        return NULL;
    }
    const char *id = lex_find(pairs, "id");
    const char *ip = lex_find(pairs, "ip");
    const char *zone = lex_find(pairs, "zone");
    const char *kind = lex_find(pairs, "kind");
    const char *risk = lex_find(pairs, "risk");
    if (!dom_valid_token(id, 32) || !dom_valid_token(zone, 16) ||
        !dom_valid_ipv4(ip) || strlen(kind) >= sizeof(node->kind)) {
        return NULL;
    }
    char upper_kind[8];
    strcpy(upper_kind, kind);
    for (size_t index = 0; upper_kind[index] != '\0'; index += 1) {
        upper_kind[index] = (char)toupper((unsigned char)upper_kind[index]);
    }
    if (strcmp(upper_kind, "EDGE") != 0 && strcmp(upper_kind, "CORE") != 0 &&
        strcmp(upper_kind, "DB") != 0 && strcmp(upper_kind, "IOT") != 0 &&
        strcmp(upper_kind, "USER") != 0) {
        return NULL;
    }
    int64_t value = 0;
    if (lex_int(risk, &value, 0, 1000) != ST_OK) {
        return NULL;
    }
    memset(node, 0, sizeof(*node));
    strcpy(node->id, id);
    strcpy(node->ip, ip);
    strcpy(node->zone, zone);
    strcpy(node->kind, upper_kind);
    strcpy(node->state, "OPEN");
    node->risk = value;
    return node;
}
