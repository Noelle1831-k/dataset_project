#include "common.hpp"
using namespace std;
using namespace engine;

static string choose(const string &value, Words allowed) {
    string word = decode_word(value, "word");
    for (const char *candidate : allowed) if (word == candidate) return word;
    throw EngineError{Status::BadArg};
}

void engine::validate_rect(i64 x, i64 y, i64 w, i64 h, i64 layer) {
    if (x < 0 || y < 0 || w < 1 || h < 1 || layer < 0 || layer > 99)
        throw EngineError{Status::BadArg};
    if (x + w > 10000 || y + h > 10000) throw EngineError{Status::Bounds};
}

i64 engine::area_of(const Element &entry) {
    return entry.w * entry.h;
}

Element engine::build_element(const Fields &fields) {
    Element entry;
    entry.id = decode_word(fields.at("id"), "id");
    entry.kind = choose(fields.at("kind"), {"shape", "icon", "image", "label"});
    entry.x = decode_int(fields.at("x"), 0, 10000);
    entry.y = decode_int(fields.at("y"), 0, 10000);
    entry.w = decode_int(fields.at("w"), 1, 10000);
    entry.h = decode_int(fields.at("h"), 1, 10000);
    entry.layer = decode_int(fields.at("layer"), 0, 99);
    entry.style = choose(fields.at("style"), {"flat", "outline", "shadow", "accent"});
    entry.label = decode_word(fields.count("label") ? fields.at("label") : "none", "label");
    validate_rect(entry.x, entry.y, entry.w, entry.h, entry.layer);
    return entry;
}

Element engine::update_element(const Element &entry, const Fields &fields) {
    Element candidate = entry;
    i64 changed = 0;
    for (const auto &pair : fields) {
        if (pair.first == "id") continue;
        ++changed;
        const string &key = pair.first;
        if (key == "kind") candidate.kind = choose(pair.second, {"shape", "icon", "image", "label"});
        else if (key == "style") candidate.style = choose(pair.second, {"flat", "outline", "shadow", "accent"});
        else if (key == "label") candidate.label = decode_word(pair.second, "label");
        else if (key == "x") candidate.x = decode_int(pair.second, 0, 10000);
        else if (key == "y") candidate.y = decode_int(pair.second, 0, 10000);
        else if (key == "w") candidate.w = decode_int(pair.second, 0, 10000);
        else if (key == "h") candidate.h = decode_int(pair.second, 0, 10000);
        else if (key == "layer") candidate.layer = decode_int(pair.second, 0, 99);
        else throw EngineError{Status::BadArg};
    }
    if (changed == 0) throw EngineError{Status::BadArg};
    validate_rect(candidate.x, candidate.y, candidate.w, candidate.h, candidate.layer);
    return candidate;
}

Grid engine::build_grid(const Fields &fields) {
    Grid grid;
    grid.cols = decode_int(fields.at("cols"), 1, 100);
    grid.rows = decode_int(fields.at("rows"), 1, 100);
    grid.cell = decode_int(fields.at("cell"), 1, 500);
    grid.gap = decode_int(fields.at("gap"), 0, 100);
    return grid;
}
