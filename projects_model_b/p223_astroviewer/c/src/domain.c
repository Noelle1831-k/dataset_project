#include "common.h"

const char *const REGISTER_KEYS[REGISTER_KEY_COUNT] = {"id", "name", "kind", "ra", "dec", "mag"};
const char *const UPDATE_KEYS[UPDATE_KEY_COUNT] = {"id", "field", "value"};
const char *const REMOVE_KEYS[REMOVE_KEY_COUNT] = {"id"};
const char *const UPDATE_FIELDS[UPDATE_FIELD_COUNT] = {"name", "kind", "ra", "dec", "mag"};

static const char *const KIND_NAMES[KIND_COUNT] = {
    "STAR", "PLANET", "GALAXY", "NEBULA", "CLUSTER"
};

const char *dom_kind_name(KindId kind) {
    int index = (int)kind;
    if (index < 0 || index >= KIND_COUNT) {
        return "STAR";
    }
    return KIND_NAMES[index];
}

StatusCode dom_parse_kind(const char *raw, KindId *out) {
    char upper[ASTRA_MAX_ID + 1];
    if (strlen(raw) > ASTRA_MAX_ID) {
        return ST_BAD_ARG;
    }
    memcpy(upper, raw, strlen(raw) + 1);
    text_upper(upper);
    for (int i = 0; i < KIND_COUNT; ++i) {
        if (strcmp(upper, KIND_NAMES[i]) == 0) {
            *out = (KindId)i;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode dom_check_invariants(const Entity *ent, Fault *fault) {
    if (ent->ra < RA_MIN || ent->ra > RA_MAX) {
        fault_raise(fault, "RANGE");
        return ST_BAD_ARG;
    }
    if (ent->dec < DEC_MIN || ent->dec > DEC_MAX) {
        fault_raise(fault, "RANGE");
        return ST_BAD_ARG;
    }
    if (ent->mag < MAG_MIN || ent->mag > MAG_MAX) {
        fault_raise(fault, "RANGE");
        return ST_BAD_ARG;
    }
    if (ent->kind == KIND_PLANET && (ent->mag < PLANET_MAG_LO || ent->mag > PLANET_MAG_HI)) {
        fault_raise(fault, "POLICY");
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode dom_build_entity(const PairSet *pairs, Entity *out, Fault *fault) {
    if (lex_require_keys(pairs, REGISTER_KEYS, REGISTER_KEY_COUNT, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    Entity ent;
    memset(&ent, 0, sizeof ent);
    if (lex_decode_id(pair_get(pairs, "id"), ent.oid, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_decode_word(pair_get(pairs, "name"), ent.name, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_decode_kind(pair_get(pairs, "kind"), &ent.kind, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_decode_int(pair_get(pairs, "ra"), RA_MIN, RA_MAX, &ent.ra, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_decode_int(pair_get(pairs, "dec"), DEC_MIN, DEC_MAX, &ent.dec, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_decode_int(pair_get(pairs, "mag"), MAG_MIN, MAG_MAX, &ent.mag, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (dom_check_invariants(&ent, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    *out = ent;
    return ST_OK;
}

StatusCode dom_decode_field(const char *field, const char *raw, FieldValue *out, Fault *fault) {
    memset(out, 0, sizeof *out);
    if (strcmp(field, "name") == 0) {
        out->is_text = 1;
        return lex_decode_word(raw, out->text, fault);
    }
    if (strcmp(field, "kind") == 0) {
        KindId kind = KIND_STAR;
        if (lex_decode_kind(raw, &kind, fault) != ST_OK) {
            return ST_BAD_ARG;
        }
        out->is_text = 1;
        memcpy(out->text, dom_kind_name(kind), strlen(dom_kind_name(kind)) + 1);
        out->number = (int64_t)kind;
        return ST_OK;
    }
    if (strcmp(field, "ra") == 0) {
        return lex_decode_int(raw, RA_MIN, RA_MAX, &out->number, fault);
    }
    if (strcmp(field, "dec") == 0) {
        return lex_decode_int(raw, DEC_MIN, DEC_MAX, &out->number, fault);
    }
    if (strcmp(field, "mag") == 0) {
        return lex_decode_int(raw, MAG_MIN, MAG_MAX, &out->number, fault);
    }
    fault_raise(fault, "ARG");
    return ST_BAD_ARG;
}

StatusCode dom_apply_field(const Entity *ent, const char *field, const FieldValue *value,
                           Entity *out, Fault *fault) {
    Entity clone = *ent;
    if (strcmp(field, "name") == 0) {
        memcpy(clone.name, value->text, strlen(value->text) + 1);
    } else if (strcmp(field, "kind") == 0) {
        clone.kind = (KindId)value->number;
    } else if (strcmp(field, "ra") == 0) {
        clone.ra = value->number;
    } else if (strcmp(field, "dec") == 0) {
        clone.dec = value->number;
    } else if (strcmp(field, "mag") == 0) {
        clone.mag = value->number;
    } else {
        fault_raise(fault, "ARG");
        return ST_BAD_ARG;
    }
    if (dom_check_invariants(&clone, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    *out = clone;
    return ST_OK;
}

void dom_render_value(const FieldValue *value, char *buf, size_t cap) {
    if (value->is_text) {
        snprintf(buf, cap, "%s", value->text);
    } else {
        i64_text(value->number, buf, cap);
    }
}

bool dom_is_visible(const Entity *ent) {
    return ent->mag <= VISIBLE_MAG;
}

void dom_render_row(const Entity *ent, char *buf, size_t cap) {
    snprintf(buf, cap, "ROW id=%s name=%s kind=%s ra=%" PRId64 " dec=%" PRId64
             " mag=%" PRId64, ent->oid, ent->name, dom_kind_name(ent->kind),
             ent->ra, ent->dec, ent->mag);
}
