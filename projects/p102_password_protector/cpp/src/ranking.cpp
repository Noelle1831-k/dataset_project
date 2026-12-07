#include "app.hpp"

using namespace std;

vector<Entry> rankedEntries(Vault &vault, int limit) {
    vector<Entry> ordered = vault.allEntries();
    sort(ordered.begin(), ordered.end(), [](const Entry &left, const Entry &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.id < right.id;
    });
    if (static_cast<int>(ordered.size()) > limit) {
        ordered.resize(static_cast<size_t>(limit));
    }
    return ordered;
}

string rankRow(int position, const Entry &entry) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "RANKED %d %d %s %d",
             position, entry.id, entry.service.c_str(), entry.score);
    return string(buffer);
}

vector<string> rankReport(Vault &vault, const vector<string> &tokens) {
    vector<string> lines;
    if (tokens.size() != 2) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    int limit = 0;
    if (!parseIntToken(tokens[1], 1, 1000000, limit)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    vector<Entry> selected = rankedEntries(vault, limit);
    char header[64];
    snprintf(header, sizeof(header), "RANK %d", static_cast<int>(selected.size()));
    lines.push_back(string(header));
    for (size_t i = 0; i < selected.size(); i += 1) {
        lines.push_back(rankRow(static_cast<int>(i) + 1, selected[i]));
    }
    return lines;
}
