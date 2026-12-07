#include "app.hpp"

using namespace std;

vector<string> cmd_query(const vector<string> &tokens, Store &store, History &hist) {
    vector<string> out;
    size_t extra = tokens.size() - 1;
    if (extra != 1 && extra != 2) {
        out.push_back("ERR ARG_COUNT");
        return out;
    }
    const string &sport = tokens[1];
    if (!is_id(sport)) {
        out.push_back("ERR BAD_ID");
        return out;
    }
    string status = "ALL";
    if (extra == 2) {
        if (!parse_status(tokens[2], status)) {
            out.push_back("ERR BAD_STATUS");
            return out;
        }
    }
    vector<string> rows;
    vector<string> ids = fixture_ids_sorted(store);
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Fixture &fixture = store.fixtures.at(ids[i]);
        if (fixture.sport != sport) {
            continue;
        }
        if (status == "PENDING" && fixture.evaluated) {
            continue;
        }
        if (status == "EVALUATED" && !fixture.evaluated) {
            continue;
        }
        string flag = fixture.evaluated ? "E" : "P";
        string pick = fixture.has_pred ? fixture.pick : "DASH";
        string actual = fixture.evaluated ? fixture.actual : "DASH";
        string row = "FIX " + ids[i] + " " + fixture.home + " " + fixture.away;
        row += " " + flag + " " + pick + " " + actual;
        rows.push_back(row);
    }
    out.push_back("QUERY " + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(rows[i]);
    }
    (void)hist;
    return out;
}
