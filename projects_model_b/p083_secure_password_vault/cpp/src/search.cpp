#include "common.hpp"
using namespace std;
using namespace engine;

vector<Entry> engine::selectEntries(const vector<Entry>& source,
    const string& vault, i64 minimum, const string& grade,
    const string& order, i64 limit) {
    vector<Entry> chosen;
    for (const Entry& entry : source) {
        if (!vault.empty() && entry.vault != vault) continue;
        if (entry.strength < minimum) continue;
        if (!grade.empty() && entry.grade != grade) continue;
        chosen.push_back(entry);
    }
    sort(chosen.begin(), chosen.end(), [&order](const Entry& a, const Entry& b) {
        if (order == "strength" && a.strength != b.strength) return a.strength > b.strength;
        if (order == "service" && a.service != b.service) return a.service < b.service;
        return a.ident < b.ident;
    });
    if (static_cast<i64>(chosen.size()) > limit) chosen.resize(static_cast<size_t>(limit));
    return chosen;
}

vector<Entry> engine::topEntries(const vector<Entry>& source, i64 count) {
    return selectEntries(source, "", 0, "", "strength", count);
}

string engine::entryLine(const Entry& entry) {
    ostringstream out;
    out << "ENTRY id=" << entry.ident << " vault=" << entry.vault
        << " service=" << entry.service << " strength=" << entry.strength
        << " grade=" << entry.grade << " version=" << entry.version;
    return out.str();
}

vector<string> engine::renderFilter(const vector<Entry>& source,
    const string& vault, i64 minimum, const string& grade,
    const string& order, i64 limit) {
    vector<Entry> matches = selectEntries(source, vault, minimum, grade, order, limit);
    vector<string> lines;
    for (const Entry& entry : matches) lines.push_back(entryLine(entry));
    lines.push_back("COUNT " + to_string(matches.size()));
    return lines;
}
