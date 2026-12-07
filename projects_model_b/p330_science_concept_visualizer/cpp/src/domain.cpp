#include "common.hpp"

using namespace std;
using namespace engine;

static bool valid_text_token(const string &raw, size_t maximum) {
    if (raw.empty() || raw.size() > maximum) return false;
    for (size_t index = 0; index < raw.size(); ++index) {
        unsigned char ch = static_cast<unsigned char>(raw[index]);
        bool first = index == 0;
        if (first && !isalnum(ch)) return false;
        if (!first && !isalnum(ch) && ch != '_' && ch != '-') return false;
    }
    return true;
}

string engine::normalize_id(const string &raw) {
    if (!valid_text_token(raw, 16)) throw ProtocolError("BAD_ARG");
    return upper_text(raw);
}

string engine::normalize_title(const string &raw) {
    if (!valid_text_token(raw, 32)) throw ProtocolError("BAD_ARG");
    return raw;
}

string engine::normalize_field(const string &raw) {
    static const set<string> fields = {
        "PHYSICS", "CHEMISTRY", "BIOLOGY", "ASTRONOMY", "ECOLOGY", "NEUROSCIENCE"
    };
    string field = upper_text(raw);
    if (fields.find(field) == fields.end()) throw ProtocolError("FIELD");
    return field;
}

static i64 decode_canonical(const string &raw, i64 lower, i64 upper) {
    if (raw.empty() || raw[0] < '1' || raw[0] > '9') throw ProtocolError("BAD_ARG");
    i64 value = 0;
    if (!parse_int(raw, value) || value < lower || value > upper) {
        throw ProtocolError("BAD_ARG");
    }
    return value;
}

i64 engine::decode_difficulty(const string &raw) {
    return decode_canonical(raw, 1, 100);
}

i64 engine::decode_depth(const string &raw) {
    return decode_canonical(raw, 1, 8);
}

Concept engine::make_concept(const string &raw_id, const string &raw_field,
                             const string &raw_difficulty,
                             const string &raw_depth,
                             const string &raw_title, i64 seq) {
    Concept concept;
    concept.concept_id = normalize_id(raw_id);
    concept.field_name = normalize_field(raw_field);
    concept.difficulty = decode_difficulty(raw_difficulty);
    concept.depth = decode_depth(raw_depth);
    concept.title = normalize_title(raw_title);
    concept.seq = seq;
    return concept;
}

Concept engine::with_updates(const Concept &concept, const Pairs &pairs) {
    if (pairs.empty()) throw ProtocolError("ARGS");
    Concept updated = concept;
    if (pairs.count("field")) updated.field_name = normalize_field(pairs.at("field"));
    if (pairs.count("difficulty")) updated.difficulty = decode_difficulty(pairs.at("difficulty"));
    if (pairs.count("depth")) updated.depth = decode_depth(pairs.at("depth"));
    if (pairs.count("title")) updated.title = normalize_title(pairs.at("title"));
    return updated;
}
