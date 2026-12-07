#include "app.hpp"

using namespace std;

string addMutation(Store &store, History &history, int athleteId,
                   const string &name, int speed, int agility, int accuracy) {
    if (store.athletes.size() >= static_cast<size_t>(CAPACITY)) {
        return "CAPACITY";
    }
    if (findAthlete(store, athleteId) != nullptr) {
        return "DUP";
    }
    Athlete athlete;
    athlete.id = athleteId;
    athlete.name = name;
    athlete.speed = speed;
    athlete.agility = agility;
    athlete.accuracy = accuracy;
    if (!addAthleteRecord(store, athlete)) {
        return "CAPACITY";
    }
    historyRecord(history, "ADD", athleteId);
    return "";
}

string setMutation(Store &store, History &history, int athleteId, int metric,
                   int value) {
    Athlete *athlete = findAthlete(store, athleteId);
    if (athlete == nullptr) {
        return "NOTFOUND";
    }
    int oldValue = metricValue(*athlete, metric);
    setAthleteMetric(store, athleteId, metric, value);
    historyRecord(history, "SET", athleteId, metric, oldValue);
    return "";
}

string deleteMutation(Store &store, History &history, int athleteId) {
    Athlete *athlete = findAthlete(store, athleteId);
    if (athlete == nullptr) {
        return "NOTFOUND";
    }
    Athlete snapshot = *athlete;
    removeAthleteRecord(store, athleteId);
    historyRecord(history, "DEL", athleteId, -1, -1, &snapshot);
    return "";
}

bool undoMutation(Store &store, History &history, string &kind,
                  int &athleteId) {
    Action action;
    if (!historyPop(history, action)) {
        return false;
    }
    if (action.kind == "ADD") {
        removeAthleteRecord(store, action.athleteId);
    } else if (action.kind == "SET") {
        Athlete *athlete = findAthlete(store, action.athleteId);
        if (athlete != nullptr && action.metric != TOTAL) {
            setAthleteMetric(store, action.athleteId, action.metric,
                             action.oldValue);
        }
    } else if (action.kind == "DEL") {
        restoreAthleteRecord(store, action.snapshot);
    }
    kind = action.kind;
    athleteId = action.athleteId;
    return true;
}
