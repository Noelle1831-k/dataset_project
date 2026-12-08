#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {
namespace search {

static bool allowed_field(const string &field) {
    return field == "PORT" || field == "PROTO" || field == "PEER"
        || field == "TIER" || field == "RISK" || field == "STATUS";
}

static bool allowed_operator(const string &op) {
    return op == "=" || op == ">=" || op == "<=" || op == ">" || op == "<";
}

static bool numeric_field(const string &field) {
    return field == "PORT" || field == "RISK";
}

bool filter_entries(const vector<Entry> &entries, const string &raw_field,
                    const string &op, const string &raw_value,
                    vector<Entry> &out) {
    string field = lex::normalize(raw_field);
    if (!allowed_field(field) || !allowed_operator(op)) return false;
    out.clear();
    if (numeric_field(field)) {
        i64 target = 0;
        if (!lex::parse_int(raw_value, -1000000, 1000000, target)) return false;
        for (const Entry &entry : entries) {
            i64 actual = field == "PORT" ? entry.port : entry.risk;
            bool hit = op == "=" ? actual == target : op == ">=" ? actual >= target
                : op == "<=" ? actual <= target : op == ">" ? actual > target : actual < target;
            if (hit) out.push_back(entry);
        }
    } else {
        string target = field == "PEER" ? raw_value : lex::normalize(raw_value);
        for (const Entry &entry : entries) {
            string actual = field == "PEER" ? entry.peer
                : field == "PROTO" ? lex::normalize(entry.proto)
                : field == "TIER" ? lex::normalize(entry.tier)
                : (entry.active ? "ACTIVE" : "REMOVED");
                        bool hit = op == "=" ? actual == target : op == ">=" ? actual >= target
                : op == "<=" ? actual <= target : op == ">" ? actual > target : actual < target;
            if (hit) out.push_back(entry);
        }
    }
    sort(out.begin(), out.end(), [](const Entry &left, const Entry &right) {
        return left.ident < right.ident;
    });
    return true;
}

vector<Entry> leaderboard(const vector<Entry> &entries, i64 limit) {
    vector<Entry> ordered = entries;
    sort(ordered.begin(), ordered.end(), [](const Entry &left, const Entry &right) {
        if (left.risk != right.risk) return left.risk > right.risk;
        if (left.port != right.port) return left.port < right.port;
        return left.ident < right.ident;
    });
    if (limit < 0 || static_cast<size_t>(limit) >= ordered.size()) return ordered;
    ordered.resize(static_cast<size_t>(limit));
    return ordered;
}

}
}
