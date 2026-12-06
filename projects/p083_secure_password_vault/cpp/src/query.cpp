#include "app.hpp"

static string lowerAscii(const string &text) {
    string result = text;
    for (size_t index = 0; index < result.size(); index += 1) {
        char ch = result[index];
        if (ch >= 'A' && ch <= 'Z') {
            result[index] = static_cast<char>(ch + 32);
        }
    }
    return result;
}

vector<string> searchEntries(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return vector<string>(1, "ERR ARG");
    }
    const string &name = tokens[1];
    const string &needle = tokens[2];
    if (!validVaultName(name)) {
        return vector<string>(1, "ERR NAME");
    }
    Vault *vault = store.findVault(name);
    if (vault == NULL) {
        return vector<string>(1, "ERR NOVAULT");
    }
    if (!validSearch(needle)) {
        return vector<string>(1, "ERR ARG");
    }
    string target = needle == "*" ? "" : lowerAscii(needle);
    vector<Entry> matches;
    vector<Entry> entries = store.vaultEntries(name);
    for (size_t index = 0; index < entries.size(); index += 1) {
        string site = lowerAscii(entries[index].site);
        if (target.empty() || site.find(target) != string::npos) {
            matches.push_back(entries[index]);
        }
    }
    sort(matches.begin(), matches.end(), [](const Entry &left, const Entry &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.eid < right.eid;
    });
    vector<string> lines;
    lines.push_back("LIST " + to_string(matches.size()));
    for (size_t index = 0; index < matches.size(); index += 1) {
        const Entry &entry = matches[index];
        lines.push_back("E " + to_string(entry.eid) + " " + entry.site + " " +
                        to_string(entry.score) + " " + entry.grade);
    }
    return lines;
}
