#include "common.hpp"
using namespace std;
using namespace engine;

static bool known_kind(const string &kind) {
    return kind == "unit" || kind == "integration" || kind == "edge" || kind == "stress";
}

Suite engine::dom_create(const string &sid, const string &kind, i64 cases, i64 coverage) {
    if (!known_kind(kind) || cases < 1 || cases > 100000 || coverage < 0 || coverage > 10000) {
        fail(Status::BadArg);
    }
    Suite suite;
    suite.sid = sid;
    suite.kind = kind;
    suite.cases = cases;
    suite.coverage = coverage;
    return suite;
}

void engine::dom_update(Suite &suite, const i64 *cases, const i64 *coverage) {
    if (cases != nullptr && (*cases < 1 || *cases > 100000)) fail(Status::BadArg);
    if (coverage != nullptr && (*coverage < 0 || *coverage > 10000)) fail(Status::BadArg);
    if (cases != nullptr) suite.cases = *cases;
    if (coverage != nullptr) suite.coverage = *coverage;
}

vector<Suite> engine::dom_clone(const vector<Suite> &rows) {
    vector<Suite> copied;
    copied.reserve(rows.size());
    for (const Suite &row : rows) copied.push_back(row);
    return copied;
}
