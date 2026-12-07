#include "common.hpp"

namespace engine {

std::string Body::tier() const {
    if (hazard >= 75) {
        return "A";
    }
    if (hazard >= 40) {
        return "B";
    }
    if (hazard >= 15) {
        return "C";
    }
    return "D";
}

i64 Body::score() const {
    i64 orbit_part = orbit / 100;
    if (orbit_part > 1000) {
        orbit_part = 1000;
    }
    return hazard * 100 + mass / 1000 + orbit_part;
}

std::string Body::row() const {
    return "ROW " + id + " " + kind + " " + std::to_string(orbit) + " " +
           std::to_string(mass) + " " + std::to_string(hazard);
}

std::string Body::line() const {
    return "BODY " + id + " " + kind + " " + std::to_string(orbit) + " " +
           std::to_string(mass) + " " + std::to_string(hazard) + " " + tier();
}

bool build_body(const std::vector<std::string> &args, Body &out, std::string &err) {
    if (args.size() != 6) {
        err = "ERR SYNTAX";
        return false;
    }
    Body body;
    if (!lex_id(args[0], body.id, err) || !lex_name(args[1], body.name, err) ||
        !lex_kind(args[2], body.kind, err)) {
        return false;
    }
    if (!lex_int(args[3], 0, 100000, body.orbit, err) ||
        !lex_int(args[4], 1, 1000000, body.mass, err) ||
        !lex_int(args[5], 0, 100, body.hazard, err)) {
        return false;
    }
    out = body;
    return true;
}

bool decode_field(const std::string &field, std::string &err) {
    if (field == "name" || field == "kind" || field == "orbit" || field == "mass" ||
        field == "hazard") {
        return true;
    }
    err = "ERR BAD_FIELD";
    return false;
}

bool decode_field_value(const std::string &field, const std::string &raw,
                        std::string &str_out, i64 &num_out, bool &is_text,
                        std::string &err) {
    if (field == "name") {
        if (!lex_name(raw, str_out, err)) {
            return false;
        }
        is_text = true;
        return true;
    }
    if (field == "kind") {
        if (!lex_kind(raw, str_out, err)) {
            return false;
        }
        is_text = true;
        return true;
    }
    is_text = false;
    if (field == "orbit") {
        return lex_int(raw, 0, 100000, num_out, err);
    }
    if (field == "mass") {
        return lex_int(raw, 1, 1000000, num_out, err);
    }
    return lex_int(raw, 0, 100, num_out, err);
}

}  // namespace engine
