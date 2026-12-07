#include "app.hpp"

#include <algorithm>

using namespace std;

static int roleWeight(const string &role) {
    if (role == "FWD") {
        return 3;
    }
    if (role == "MID") {
        return 2;
    }
    if (role == "DEF") {
        return 2;
    }
    return 3;
}

int groupMean(const State &state, const vector<string> &roles) {
    int total = 0;
    int weight = 0;
    for (size_t index = 0; index < state.roster.size(); index += 1) {
        const Athlete &athlete = state.roster[index];
        bool selected = false;
        for (size_t r = 0; r < roles.size(); r += 1) {
            if (athlete.role == roles[r]) {
                selected = true;
                break;
            }
        }
        if (!selected) {
            continue;
        }
        int w = roleWeight(athlete.role);
        total += athlete.skill * w;
        weight += w;
    }
    if (weight == 0) {
        return 0;
    }
    return total / weight;
}

int attackRating(const State &state) {
    return groupMean(state, {"FWD", "MID"});
}

int defenseRating(const State &state) {
    return groupMean(state, {"DEF", "GK"});
}

int athleteRating(const Athlete &athlete) {
    return athlete.skill * 3 + athlete.matches * 2;
}

static bool rankCompare(const Athlete &left, const Athlete &right) {
    int leftRating = athleteRating(left);
    int rightRating = athleteRating(right);
    if (leftRating != rightRating) {
        return leftRating > rightRating;
    }
    if (left.skill != right.skill) {
        return left.skill > right.skill;
    }
    return left.id < right.id;
}

vector<Athlete> rankedAthletes(const State &state, int limit) {
    int cap = limit;
    if (cap > CAPACITY) {
        cap = CAPACITY;
    }
    vector<Athlete> ordered = state.roster;
    sort(ordered.begin(), ordered.end(), rankCompare);
    vector<Athlete> result;
    size_t index = 0;
    while (index < ordered.size() && static_cast<int>(index) < cap) {
        result.push_back(ordered[index]);
        index += 1;
    }
    return result;
}

vector<string> rankLines(const State &state, int limit) {
    vector<string> lines;
    vector<Athlete> ordered = rankedAthletes(state, limit);
    int position = 1;
    for (size_t index = 0; index < ordered.size(); index += 1) {
        lines.push_back("RANK " + to_string(position) + " " +
                        to_string(ordered[index].id) + " " + ordered[index].name +
                        " " + to_string(athleteRating(ordered[index])));
        position += 1;
    }
    lines.push_back("END " + to_string(position - 1));
    return lines;
}

int topRating(const State &state) {
    int best = 0;
    for (size_t index = 0; index < state.roster.size(); index += 1) {
        int value = athleteRating(state.roster[index]);
        if (value > best) {
            best = value;
        }
    }
    return best;
}
