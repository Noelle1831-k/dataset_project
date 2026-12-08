#include "common.h"

static bool dom_valid_ident(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 32) return false;
    for (size_t index = 0; index < length; index++) {
        unsigned char ch = (unsigned char)text[index];
        if (ch < 0x21 || ch > 0x7e) return false;
    }
    return true;
}

static bool dom_valid_proto(const char *text) {
    return strcmp(text, "TCP") == 0 || strcmp(text, "UDP") == 0;
}

static bool dom_valid_tier(const char *text) {
    return strcmp(text, "TRUSTED") == 0 || strcmp(text, "GUEST") == 0
        || strcmp(text, "UNKNOWN") == 0;
}

bool dom_valid_field(const char *field) {
    return strcmp(field, "PORT") == 0 || strcmp(field, "PROTO") == 0
        || strcmp(field, "PEER") == 0 || strcmp(field, "TIER") == 0
        || strcmp(field, "RISK") == 0;
}

static bool dom_copy(char *dest, size_t cap, const char *source) {
    size_t length = strlen(source);
    if (length >= cap) return false;
    memcpy(dest, source, length + 1);
    return true;
}

bool dom_make_entry(const char *ident, int64_t port, const char *proto,
                    const char *peer, const char *tier, int64_t risk, DomEntry *out) {
    char protocol[DOM_ENUM_CAP];
    char grade[DOM_ENUM_CAP];
    if (!dom_valid_ident(ident) || !dom_copy(protocol, sizeof(protocol), proto)
        || !dom_copy(grade, sizeof(grade), tier)) return false;
    lex_upper(protocol);
    lex_upper(grade);
    if (!dom_valid_proto(protocol) || !dom_valid_tier(grade)) return false;
    if (strlen(peer) == 0 || strlen(peer) >= DOM_PEER_CAP) return false;
    memset(out, 0, sizeof(*out));
    if (!dom_copy(out->ident, sizeof(out->ident), ident)
        || !dom_copy(out->proto, sizeof(out->proto), protocol)
        || !dom_copy(out->peer, sizeof(out->peer), peer)
        || !dom_copy(out->tier, sizeof(out->tier), grade)) return false;
    out->port = port;
    out->risk = risk;
    out->active = true;
    return true;
}

bool dom_update_entry(DomEntry *entry, const char *field, const char *raw) {
    if (!dom_valid_field(field)) return false;
    if (strcmp(field, "PEER") == 0) {
        if (strlen(raw) == 0 || strlen(raw) >= DOM_PEER_CAP) return false;
        return dom_copy(entry->peer, sizeof(entry->peer), raw);
    }
    if (strcmp(field, "PROTO") == 0 || strcmp(field, "TIER") == 0) {
        char value[DOM_ENUM_CAP];
        if (!dom_copy(value, sizeof(value), raw)) return false;
        lex_upper(value);
        if (strcmp(field, "PROTO") == 0) {
            if (!dom_valid_proto(value)) return false;
            return dom_copy(entry->proto, sizeof(entry->proto), value);
        }
        if (!dom_valid_tier(value)) return false;
        return dom_copy(entry->tier, sizeof(entry->tier), value);
    }
    bool ok = false;
    int64_t high = strcmp(field, "PORT") == 0 ? 65535 : 1000;
    int64_t value = lex_parse_int(raw, 0, high, &ok);
    if (!ok) return false;
    if (strcmp(field, "PORT") == 0) entry->port = value;
    else entry->risk = value;
    return true;
}
