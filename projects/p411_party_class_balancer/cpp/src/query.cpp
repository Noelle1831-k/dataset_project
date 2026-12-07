#include "app.hpp"
using namespace std;

vector<ClassRec> selectRole(const vector<ClassRec> &items, const string &role) {
    if (role.empty()) { return items; }
    vector<ClassRec> chosen;
    for (const ClassRec &rec : items) {
        if (rec.role == role) { chosen.push_back(rec); }
    }
    return chosen;
}

int countRole(const vector<ClassRec> &items, const string &role) {
    int count = 0;
    for (const ClassRec &rec : items) {
        if (rec.role == role) { count += 1; }
    }
    return count;
}

string listRecords(const Store &store, const vector<string> &tokens) {
    string role;
    if (tokens.size() == 1) { role = ""; }
    else if (tokens.size() == 2 && validRole(tokens[1])) { role = tokens[1]; }
    else { return tokens.size() > 2 ? "ERR SYNTAX" : "ERR ROLE"; }
    vector<ClassRec> chosen = selectRole(store.ordered(), role);
    string result = "LIST " + to_string(chosen.size());
    for (const ClassRec &rec : chosen) {
        result += "\n- " + rec.id + " " + rec.role + " " + to_string(rec.power) +
                  " " + to_string(rec.cost) + " " + to_string(rec.synergy);
    }
    return result;
}
