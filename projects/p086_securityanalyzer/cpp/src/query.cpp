#include "app.hpp"

using namespace std;

vector<Vuln *> eligible(Store &store, int minSev) {
    vector<Vuln *> rows;
    vector<string> ids = store.vulnIds();
    for (size_t i = 0; i < ids.size(); i += 1) {
        Vuln *vuln = store.vuln(ids[i]);
        if (vuln->severity >= minSev) {
            rows.push_back(vuln);
        }
    }
    return rows;
}

vector<Vuln *> openFindings(Store &store) {
    vector<Vuln *> rows;
    vector<string> ids = store.vulnIds();
    for (size_t i = 0; i < ids.size(); i += 1) {
        Vuln *vuln = store.vuln(ids[i]);
        if (vuln->patched == 0) {
            rows.push_back(vuln);
        }
    }
    return rows;
}

vector<Vuln *> assetFindings(Store &store, const string &aid, bool onlyOpen) {
    vector<Vuln *> rows;
    vector<string> ids = store.vulnIds();
    for (size_t i = 0; i < ids.size(); i += 1) {
        Vuln *vuln = store.vuln(ids[i]);
        if (vuln->aid != aid) {
            continue;
        }
        if (onlyOpen && vuln->patched == 1) {
            continue;
        }
        rows.push_back(vuln);
    }
    return rows;
}

vector<string> listFindings(Store &store, int minSev) {
    vector<Vuln *> rows = eligible(store, minSev);
    vector<string> lines;
    for (size_t i = 0; i < rows.size(); i += 1) {
        Vuln *vuln = rows[i];
        string text = "VULN " + vuln->vid + " " + vuln->aid + " ";
        text += to_string(vuln->severity) + " " + to_string(vuln->scoreBp);
        text += " " + to_string(vuln->patched);
        lines.push_back(text);
    }
    lines.push_back("END " + to_string(rows.size()));
    return lines;
}
