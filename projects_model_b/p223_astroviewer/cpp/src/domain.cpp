#include "common.hpp"

namespace engine {
namespace dom {

const std::vector<std::string> REGISTER_KEYS = {"id", "name", "kind", "ra", "dec", "mag"};
const std::vector<std::string> UPDATE_FIELDS = {"name", "kind", "ra", "dec", "mag"};

namespace {
const char *const KIND_NAMES[KIND_COUNT] = {"STAR", "PLANET", "GALAXY", "NEBULA", "CLUSTER"};
}  // namespace

const char *kind_name(Kind kind) {
    return KIND_NAMES[static_cast<int>(kind)];
}

Kind kind_from_index(int index) {
    switch (index) {
        case 0:
            return Kind::Star;
        case 1:
            return Kind::Planet;
        case 2:
            return Kind::Galaxy;
        case 3:
            return Kind::Nebula;
        default:
            return Kind::Cluster;
    }
}

int kind_index(Kind kind) {
    return static_cast<int>(kind);
}

Status parse_kind(const std::string &raw, Kind &out) {
    std::string upper = to_upper(raw);
    for (int i = 0; i < KIND_COUNT; ++i) {
        if (upper == KIND_NAMES[i]) {
            out = kind_from_index(i);
            return Status::Ok;
        }
    }
    return Status::BadArg;
}

void check_invariants(const Entity &ent) {
    if (ent.ra < RA_MIN || ent.ra > RA_MAX) {
        fail("RANGE");
    }
    if (ent.dec < DEC_MIN || ent.dec > DEC_MAX) {
        fail("RANGE");
    }
    if (ent.mag < MAG_MIN || ent.mag > MAG_MAX) {
        fail("RANGE");
    }
    if (ent.kind == Kind::Planet && (ent.mag < PLANET_MAG_LO || ent.mag > PLANET_MAG_HI)) {
        fail("POLICY");
    }
}

Entity build_entity(const std::map<std::string, std::string> &pairs) {
    lex::require_keys(pairs, REGISTER_KEYS);
    Entity ent;
    ent.oid = lex::decode_id(pairs.at("id"));
    ent.name = lex::decode_word(pairs.at("name"));
    ent.kind = lex::decode_kind(pairs.at("kind"));
    ent.ra = lex::decode_int(pairs.at("ra"), RA_MIN, RA_MAX);
    ent.dec = lex::decode_int(pairs.at("dec"), DEC_MIN, DEC_MAX);
    ent.mag = lex::decode_int(pairs.at("mag"), MAG_MIN, MAG_MAX);
    check_invariants(ent);
    return ent;
}

FieldValue decode_field(const std::string &field, const std::string &raw) {
    FieldValue out;
    if (field == "name") {
        out.is_text = true;
        out.text = lex::decode_word(raw);
    } else if (field == "kind") {
        Kind kind = lex::decode_kind(raw);
        out.is_text = true;
        out.text = kind_name(kind);
        out.number = static_cast<i64>(kind);
    } else if (field == "ra") {
        out.number = lex::decode_int(raw, RA_MIN, RA_MAX);
    } else if (field == "dec") {
        out.number = lex::decode_int(raw, DEC_MIN, DEC_MAX);
    } else if (field == "mag") {
        out.number = lex::decode_int(raw, MAG_MIN, MAG_MAX);
    } else {
        fail("ARG");
    }
    return out;
}

Entity apply_field(const Entity &ent, const std::string &field, const FieldValue &value) {
    Entity clone = ent;
    if (field == "name") {
        clone.name = value.text;
    } else if (field == "kind") {
        clone.kind = kind_from_index(static_cast<int>(value.number));
    } else if (field == "ra") {
        clone.ra = value.number;
    } else if (field == "dec") {
        clone.dec = value.number;
    } else if (field == "mag") {
        clone.mag = value.number;
    } else {
        fail("ARG");
    }
    check_invariants(clone);
    return clone;
}

std::string render_value(const FieldValue &value) {
    return value.is_text ? value.text : itos(value.number);
}

bool is_visible(const Entity &ent) {
    return ent.mag <= VISIBLE_MAG;
}

std::string render_row(const Entity &ent) {
    return "ROW id=" + ent.oid + " name=" + ent.name
        + " kind=" + kind_name(ent.kind) + " ra=" + itos(ent.ra)
        + " dec=" + itos(ent.dec) + " mag=" + itos(ent.mag);
}

}  // namespace dom
}  // namespace engine
