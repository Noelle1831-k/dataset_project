#include "common.hpp"

using namespace std;
using namespace engine;

i64 Record::score() const {
    return 120 * cyclomatic + 90 * nesting + duplication / 25 + loc / 10;
}

string Record::risk() const {
    i64 value = score();
    if (value >= 4000) return "CRITICAL";
    if (value >= 2500) return "HIGH";
    if (value >= 1200) return "MEDIUM";
    return "LOW";
}

vector<string> Record::suggestions() const {
    vector<string> advice;
    if (cyclomatic >= 15) advice.push_back("REDUCE_BRANCHING");
    if (nesting >= 5) advice.push_back("FLATTEN_NESTING");
    if (duplication >= 2000) advice.push_back("EXTRACT_DUPLICATE");
    if (loc >= 200) advice.push_back("SPLIT_FUNCTION");
    if (advice.empty()) advice.push_back("NONE");
    return advice;
}

Record engine::revised_record(const Record &base, const map<string, i64> &updates) {
    Record next = base;
    for (const auto &item : updates) {
        if (item.first == "cyclomatic") next.cyclomatic = item.second;
        else if (item.first == "nesting") next.nesting = item.second;
        else if (item.first == "duplication") next.duplication = item.second;
        else if (item.first == "loc") next.loc = item.second;
    }
    next.revisions = base.revisions + 1;
    return next;
}
