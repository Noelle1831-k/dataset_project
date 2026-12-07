#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
const vector<string> KINDS = {"STAR", "PLANET", "GALAXY", "NEBULA"};
const vector<string> FIELDS = {"kind", "magnitude", "ra", "dec", "constellation"};

string validKind(const string &raw) {
    string kind;
    for (char ch : raw) kind.push_back(static_cast<char>(toupper(ch)));
    if (find(KINDS.begin(), KINDS.end(), kind) == KINDS.end()) reject(Status::BadArg);
    return kind;
}

void assignField(Celestial &object, const string &key, const string &raw) {
    if (key == "kind") object.kind = validKind(raw);
    else if (key == "constellation") object.constellation = parseName(raw, true, 20);
    else if (key == "magnitude") object.magnitude = parseInt(raw, 0, 3000);
    else if (key == "ra") object.ra = parseInt(raw, 0, 35999);
    else if (key == "dec") object.dec = parseInt(raw, -9000, 9000);
    else reject(Status::BadField);
}
}

Celestial engine::buildObject(const vector<string> &fields) {
    if (fields.size() != 6) reject(Status::Syntax);
    Celestial object;
    object.id = parseIdentifier(fields[0]);
    object.kind = validKind(fields[1]);
    object.magnitude = parseInt(fields[2], 0, 3000);
    object.ra = parseInt(fields[3], 0, 35999);
    object.dec = parseInt(fields[4], -9000, 9000);
    object.constellation = parseName(fields[5], true, 20);
    return object;
}

Celestial engine::applyFields(const Celestial &object,
                              const vector<pair<string, string>> &changes) {
    if (changes.empty()) reject(Status::Syntax);
    Celestial updated = object;
    for (const auto &change : changes) {
        if (find(FIELDS.begin(), FIELDS.end(), change.first) == FIELDS.end()) {
            reject(Status::BadField);
        }
        assignField(updated, change.first, change.second);
    }
    return updated;
}
