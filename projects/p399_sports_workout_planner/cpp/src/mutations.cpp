#include "app.hpp"

using namespace std;

string initPlanner(State &state, const vector<string> &tokens) {
    if (state.ready) {
        return "ERR ALREADY_INIT";
    }
    if (tokens.size() != 4) {
        return "ERR SYNTAX";
    }
    string sport;
    if (!parseChoice(tokens[1], SPORTS, sport)) {
        return "ERR BAD_SPORT";
    }
    string goal;
    if (!parseChoice(tokens[2], GOALS, goal)) {
        return "ERR BAD_GOAL";
    }
    int target = 0;
    if (!inRange(tokens[3], 1, 10000, target)) {
        return "ERR BAD_ARG";
    }
    state.ready = true;
    state.sport = sport;
    state.goal = goal;
    state.target = target;
    state.count = 0;
    state.historyCount = 0;
    return "OK INIT " + sport + " " + goal + " target=" + to_string(target);
}

string addExercise(State &state, const vector<string> &tokens) {
    if (!state.ready) {
        return "ERR NO_INIT";
    }
    if (tokens.size() != 7) {
        return "ERR SYNTAX";
    }
    string exId;
    if (!parseId(tokens[1], exId)) {
        return "ERR BAD_ID";
    }
    string kind;
    if (!parseChoice(tokens[2], TYPES, kind)) {
        return "ERR BAD_TYPE";
    }
    int setsCount = 0;
    int reps = 0;
    int load = 0;
    int duration = 0;
    if (!inRange(tokens[3], 1, 20, setsCount)) {
        return "ERR BAD_ARG";
    }
    if (!inRange(tokens[4], 0, 500, reps)) {
        return "ERR BAD_ARG";
    }
    if (!inRange(tokens[5], 0, 500, load)) {
        return "ERR BAD_ARG";
    }
    if (!inRange(tokens[6], 1, 600, duration)) {
        return "ERR BAD_ARG";
    }
    if (lookupExercise(state, exId) != nullptr) {
        return "ERR DUP_ID";
    }
    Exercise record = createRecord(exId, kind, setsCount, reps, load, duration);
    if (!insertExercise(state, record)) {
        return "ERR LIMIT";
    }
    recordAction(state, "ADD", exId, nullptr);
    return "OK ADD " + exId;
}

string updateExercise(State &state, const vector<string> &tokens) {
    if (!state.ready) {
        return "ERR NO_INIT";
    }
    if (tokens.size() != 6) {
        return "ERR SYNTAX";
    }
    string exId;
    if (!parseId(tokens[1], exId)) {
        return "ERR BAD_ID";
    }
    Exercise *target = lookupExercise(state, exId);
    if (target == nullptr) {
        return "ERR NOT_FOUND";
    }
    int setsCount = 0;
    int reps = 0;
    int load = 0;
    int duration = 0;
    if (!inRange(tokens[2], 1, 20, setsCount)) {
        return "ERR BAD_ARG";
    }
    if (!inRange(tokens[3], 0, 500, reps)) {
        return "ERR BAD_ARG";
    }
    if (!inRange(tokens[4], 0, 500, load)) {
        return "ERR BAD_ARG";
    }
    if (!inRange(tokens[5], 1, 600, duration)) {
        return "ERR BAD_ARG";
    }
    Exercise snapshot = *target;
    recordAction(state, "UPDATE", exId, &snapshot);
    target->sets = setsCount;
    target->reps = reps;
    target->load = load;
    target->duration = duration;
    return "OK UPDATE " + exId;
}

string removeExercise(State &state, const vector<string> &tokens) {
    if (!state.ready) {
        return "ERR NO_INIT";
    }
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    string exId;
    if (!parseId(tokens[1], exId)) {
        return "ERR BAD_ID";
    }
    Exercise *target = lookupExercise(state, exId);
    if (target == nullptr) {
        return "ERR NOT_FOUND";
    }
    Exercise snapshot = *target;
    recordAction(state, "REMOVE", exId, &snapshot);
    deleteExercise(state, exId);
    return "OK REMOVE " + exId;
}

string logSession(State &state, const vector<string> &tokens) {
    if (!state.ready) {
        return "ERR NO_INIT";
    }
    if (tokens.size() != 4) {
        return "ERR SYNTAX";
    }
    string exId;
    if (!parseId(tokens[1], exId)) {
        return "ERR BAD_ID";
    }
    Exercise *target = lookupExercise(state, exId);
    if (target == nullptr) {
        return "ERR NOT_FOUND";
    }
    int actualReps = 0;
    int rpe = 0;
    if (!inRange(tokens[2], 0, 5000, actualReps)) {
        return "ERR BAD_ARG";
    }
    if (!inRange(tokens[3], 1, 10, rpe)) {
        return "ERR BAD_ARG";
    }
    Exercise snapshot = *target;
    recordAction(state, "LOG", exId, &snapshot);
    target->sessions += 1;
    target->totalReps += actualReps;
    if (rpe > target->rpeMax) {
        target->rpeMax = rpe;
    }
    int score = recordScore(*target);
    return "OK LOG " + exId + " sessions=" + to_string(target->sessions) +
           " reps=" + to_string(target->totalReps) + " score=" + to_string(score);
}
