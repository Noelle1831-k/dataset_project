#include "app.hpp"

using namespace std;

namespace {
int countSamePassword(Vault &vault, const Entry &target) {
    int matches = 0;
    vector<Entry> entries = vault.allEntries();
    for (size_t i = 0; i < entries.size(); i += 1) {
        if (entries[i].password == target.password) {
            matches += 1;
        }
    }
    return matches;
}

bool matchesFilter(const Entry &entry, int minScore, const string *prefix) {
    if (entry.score < minScore) {
        return false;
    }
    if (prefix != NULL && entry.service.compare(0, prefix->size(), *prefix) != 0) {
        return false;
    }
    return true;
}
}

string riskFlags(Vault &vault, const Entry &entry) {
    string flags;
    if (entry.score < 50) {
        flags += "W";
    }
    if (countSamePassword(vault, entry) > 1) {
        flags += "R";
    }
    return flags.empty() ? "-" : flags;
}

string showAccount(Vault &vault, int ident) {
    Entry *entry = vault.get(ident);
    if (entry == NULL) {
        return "ERR NOT_FOUND";
    }
    string flags = riskFlags(vault, *entry);
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "ACCOUNT %d %s %s ******** %d %s",
             entry->id, entry->service.c_str(), entry->username.c_str(),
             entry->score, flags.c_str());
    return string(buffer);
}

vector<string> listAccounts(Vault &vault, int minScore, const string *prefix) {
    vector<Entry> entries = vault.allEntries();
    vector<string> lines;
    lines.push_back("LIST 0");
    int selected = 0;
    for (size_t i = 0; i < entries.size(); i += 1) {
        if (!matchesFilter(entries[i], minScore, prefix)) {
            continue;
        }
        string flags = riskFlags(vault, entries[i]);
        char buffer[256];
        snprintf(buffer, sizeof(buffer), "ITEM %d %s %s %d %s",
                 entries[i].id, entries[i].service.c_str(), entries[i].username.c_str(),
                 entries[i].score, flags.c_str());
        lines.push_back(string(buffer));
        selected += 1;
    }
    char header[64];
    snprintf(header, sizeof(header), "LIST %d", selected);
    lines[0] = string(header);
    return lines;
}
