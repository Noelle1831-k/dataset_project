#include "common.h"

void dom_lower(char *dst, size_t cap, const char *src) {
    size_t index = 0;
    while (src[index] != '\0' && index + 1 < cap) {
        dst[index] = (char)tolower((unsigned char)src[index]);
        ++index;
    }
    if (cap > 0) {
        dst[index] = '\0';
    }
}

bool dom_is_role(const char *role) {
    return strcmp(role, "cowboy") == 0 || strcmp(role, "outlaw") == 0
        || strcmp(role, "deputy") == 0 || strcmp(role, "townsfolk") == 0;
}

bool dom_is_weapon(const char *weapon) {
    return strcmp(weapon, "revolver") == 0 || strcmp(weapon, "shotgun") == 0
        || strcmp(weapon, "rifle") == 0;
}

int64_t dom_defense(const char *role) {
    if (strcmp(role, "cowboy") == 0) return 2;
    if (strcmp(role, "outlaw") == 0) return 1;
    if (strcmp(role, "deputy") == 0) return 4;
    return 0;
}

int64_t dom_score(const Combatant *entity) {
    return entity->bounty / 10 + entity->kills * 100 + entity->hp * 2
        + entity->ammo * 3 + entity->acc / 100;
}

void dom_clone(Combatant *dst, const Combatant *src) {
    *dst = *src;
}

StatusCode dom_read_text(const Parsed *parsed, const char *key,
                         char *dst, size_t cap) {
    int index = lex_key_index(parsed, key);
    if (index < 0 || parsed->args[index].value[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (strlen(parsed->args[index].value) >= cap) {
        return ST_BAD_ARG;
    }
    strcpy(dst, parsed->args[index].value);
    return ST_OK;
}

StatusCode dom_read_int(const Parsed *parsed, const char *key, int64_t low,
                        int64_t high, bool optional, int64_t fallback,
                        int64_t *out) {
    int index = lex_key_index(parsed, key);
    if (index < 0) {
        if (!optional) {
            return ST_BAD_ARG;
        }
        *out = fallback;
        return ST_OK;
    }
    return lex_parse_i64(parsed->args[index].value, low, high, out);
}

static bool dom_identifier(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 16
        || !isalpha((unsigned char)text[0])) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_'
            && text[index] != '-') {
            return false;
        }
    }
    return true;
}

static bool dom_name(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 24) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_'
            && text[index] != '-') {
            return false;
        }
    }
    return true;
}

StatusCode dom_build(const Parsed *parsed, Combatant *out) {
    char ident[32];
    char name[40];
    char role[20];
    char weapon[16];
    StatusCode status = dom_read_text(parsed, "id", ident, sizeof(ident));
    if (status != ST_OK || !dom_identifier(ident)) {
        return ST_BAD_ARG;
    }
    status = dom_read_text(parsed, "name", name, sizeof(name));
    if (status != ST_OK || !dom_name(name)) {
        return ST_BAD_ARG;
    }
    status = dom_read_text(parsed, "role", role, sizeof(role));
    if (status != ST_OK) {
        return ST_BAD_ARG;
    }
    dom_lower(role, sizeof(role), role);
    if (!dom_is_role(role)) {
        return ST_ROLE;
    }
    int weapon_index = lex_key_index(parsed, "weapon");
    if (weapon_index < 0) {
        strcpy(weapon, "revolver");
    } else {
        dom_lower(weapon, sizeof(weapon), parsed->args[weapon_index].value);
        if (!dom_is_weapon(weapon)) {
            return ST_WEAPON;
        }
    }
    memset(out, 0, sizeof(*out));
    dom_lower(out->ident, sizeof(out->ident), ident);
    strcpy(out->name, name);
    strcpy(out->role, role);
    strcpy(out->weapon, weapon);
    strcpy(out->status, "up");
    status = dom_read_int(parsed, "hp", 1, 200, false, 0, &out->hp);
    if (status != ST_OK) return status;
    status = dom_read_int(parsed, "ammo", 0, 50, false, 0, &out->ammo);
    if (status != ST_OK) return status;
    status = dom_read_int(parsed, "acc", 0, 10000, false, 0, &out->acc);
    if (status != ST_OK) return status;
    status = dom_read_int(parsed, "bounty", 0, 1000000, false, 0, &out->bounty);
    if (status != ST_OK) return status;
    return ST_OK;
}
