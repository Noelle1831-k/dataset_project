#include "common.h"

typedef struct {
    const char *name;
    const char *role;
} ClassRow;

static const ClassRow CLASS_TABLE[] = {
    {"WARRIOR", "tank"}, {"PALADIN", "tank"}, {"PRIEST", "heal"},
    {"MAGE", "dps"},     {"ROGUE", "dps"},    {"RANGER", "dps"},
};

static const char *const FIELD_NAMES[] = {"class", "atk", "def", "sup"};
static const char *const ROLE_NAMES[] = {"tank", "heal", "dps"};
#define CLASS_COUNT ((int)(sizeof(CLASS_TABLE) / sizeof(CLASS_TABLE[0])))
#define FIELD_COUNT ((int)(sizeof(FIELD_NAMES) / sizeof(FIELD_NAMES[0])))
#define ROLE_COUNT ((int)(sizeof(ROLE_NAMES) / sizeof(ROLE_NAMES[0])))

static bool dom_is_stat(int64_t value) {
    return value >= 0 && value <= 100;
}

bool dom_normalize_class(const char *text, char *out, size_t out_size) {
    if (text == NULL) {
        return false;
    }
    char upper[16];
    size_t length = strlen(text);
    if (length >= sizeof(upper)) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        upper[index] = (char)toupper((unsigned char)text[index]);
    }
    upper[length] = '\0';
    for (int index = 0; index < CLASS_COUNT; index++) {
        if (strcmp(upper, CLASS_TABLE[index].name) == 0) {
            snprintf(out, out_size, "%s", upper);
            return true;
        }
    }
    return false;
}

bool dom_role_of(const char *klass, char *out, size_t out_size) {
    for (int index = 0; index < CLASS_COUNT; index++) {
        if (strcmp(klass, CLASS_TABLE[index].name) == 0) {
            snprintf(out, out_size, "%s", CLASS_TABLE[index].role);
            return true;
        }
    }
    return false;
}

bool dom_valid_field(const char *field) {
    for (int index = 0; index < FIELD_COUNT; index++) {
        if (strcmp(field, FIELD_NAMES[index]) == 0) {
            return true;
        }
    }
    return false;
}

bool dom_valid_role(const char *role) {
    for (int index = 0; index < ROLE_COUNT; index++) {
        if (strcmp(role, ROLE_NAMES[index]) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode dom_build_member(const char *ident, const char *klass, int64_t atk,
                            int64_t def, int64_t sup, Member *out) {
    if (!lex_valid_id(ident)) {
        return ST_BAD_ARG;
    }
    char name[8];
    if (!dom_normalize_class(klass, name, sizeof(name))) {
        return ST_BAD_VALUE;
    }
    if (!dom_is_stat(atk) || !dom_is_stat(def) || !dom_is_stat(sup)) {
        return ST_BAD_VALUE;
    }
    memset(out, 0, sizeof(Member));
    snprintf(out->ident, sizeof(out->ident), "%s", ident);
    snprintf(out->klass, sizeof(out->klass), "%s", name);
    dom_role_of(name, out->role, sizeof(out->role));
    out->atk = atk;
    out->def = def;
    out->sup = sup;
    return ST_OK;
}

Member dom_with_class(const Member *member, const char *klass) {
    Member updated = *member;
    snprintf(updated.klass, sizeof(updated.klass), "%s", klass);
    dom_role_of(klass, updated.role, sizeof(updated.role));
    return updated;
}

Member dom_with_number(const Member *member, const char *field, int64_t value) {
    Member updated = *member;
    if (strcmp(field, "atk") == 0) {
        updated.atk = value;
    } else if (strcmp(field, "def") == 0) {
        updated.def = value;
    } else {
        updated.sup = value;
    }
    return updated;
}

int64_t dom_number_field(const Member *member, const char *field) {
    if (strcmp(field, "atk") == 0) {
        return member->atk;
    }
    if (strcmp(field, "def") == 0) {
        return member->def;
    }
    return member->sup;
}

void dom_member_line(const Member *member, char *out, size_t out_size) {
    snprintf(out, out_size,
             "MEMBER id=%s class=%s role=%s atk=%" PRId64 " def=%" PRId64
             " sup=%" PRId64 " total=%" PRId64,
             member->ident, member->klass, member->role, member->atk,
             member->def, member->sup, member->atk + member->def + member->sup);
}
