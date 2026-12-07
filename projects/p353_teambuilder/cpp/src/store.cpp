#include "app.hpp"

using namespace std;

State makeState() {
    State state;
    state.budget = 0;
    state.tick = 0;
    return state;
}

void resetState(State &state, int budget) {
    state.budget = budget;
    state.tick = 0;
    state.roster.clear();
    state.matches.clear();
    state.log.clear();
    state.history.clear();
}

Athlete makeAthlete(int aid, const string &name, const string &role,
                    int cost, int skill) {
    Athlete athlete;
    athlete.id = aid;
    athlete.name = name;
    athlete.role = role;
    athlete.cost = cost;
    athlete.skill = skill;
    athlete.matches = 0;
    return athlete;
}

Athlete *findAthlete(State &state, int aid) {
    for (size_t index = 0; index < state.roster.size(); index += 1) {
        if (state.roster[index].id == aid) {
            return &state.roster[index];
        }
    }
    return NULL;
}

bool addAthlete(State &state, const Athlete &athlete) {
    if (rosterCount(state) >= CAPACITY) {
        return false;
    }
    state.roster.push_back(athlete);
    return true;
}

bool removeAthlete(State &state, int aid) {
    for (size_t index = 0; index < state.roster.size(); index += 1) {
        if (state.roster[index].id == aid) {
            state.roster.erase(state.roster.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

int rosterCount(const State &state) {
    return static_cast<int>(state.roster.size());
}

int totalSkill(const State &state) {
    int total = 0;
    for (size_t index = 0; index < state.roster.size(); index += 1) {
        total += state.roster[index].skill;
    }
    return total;
}

int totalSpent(const State &state) {
    int spent = 0;
    for (size_t index = 0; index < state.roster.size(); index += 1) {
        spent += state.roster[index].cost;
    }
    return spent;
}

vector<Athlete> cloneRoster(const State &state) {
    vector<Athlete> copy;
    copy.reserve(state.roster.size());
    for (size_t index = 0; index < state.roster.size(); index += 1) {
        copy.push_back(state.roster[index]);
    }
    return copy;
}

vector<MatchEntry> cloneMatches(const State &state) {
    vector<MatchEntry> copy;
    copy.reserve(state.matches.size());
    for (size_t index = 0; index < state.matches.size(); index += 1) {
        copy.push_back(state.matches[index]);
    }
    return copy;
}
