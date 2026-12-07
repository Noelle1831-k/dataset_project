#include "app.hpp"

#include <algorithm>

using namespace std;

static bool idOrder(const Athlete &left, const Athlete &right) {
    return left.id < right.id;
}

string athleteLine(const Athlete &athlete) {
    return "ATHLETE " + to_string(athlete.id) + " " + athlete.name + " " +
           athlete.role + " " + to_string(athlete.cost) + " " +
           to_string(athlete.skill) + " " + to_string(athlete.matches);
}

vector<string> listLines(const State &state, const vector<string> &args) {
    if (args.size() > 1) {
        return {"ERR SYNTAX"};
    }
    string role = "";
    if (args.size() == 1) {
        if (!isRole(args[0])) {
            return {"ERR ROLE"};
        }
        role = args[0];
    }
    vector<Athlete> ordered = state.roster;
    sort(ordered.begin(), ordered.end(), idOrder);
    vector<string> lines;
    int shown = 0;
    for (size_t index = 0; index < ordered.size(); index += 1) {
        if (!role.empty() && ordered[index].role != role) {
            continue;
        }
        lines.push_back(athleteLine(ordered[index]));
        shown += 1;
    }
    lines.push_back("END " + to_string(shown));
    return lines;
}

vector<string> showLines(const State &state, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    int aid = 0;
    if (!parseBounded(args[0], 1, 9999, aid)) {
        return {"ERR RANGE"};
    }
    for (size_t index = 0; index < state.roster.size(); index += 1) {
        if (state.roster[index].id == aid) {
            return {athleteLine(state.roster[index])};
        }
    }
    return {"ERR NO_ID"};
}
