#include "app.hpp"

using namespace std;

int metricValue(const Athlete &athlete, int metric) {
    if (metric == SPEED) {
        return athlete.speed;
    }
    if (metric == AGILITY) {
        return athlete.agility;
    }
    if (metric == ACCURACY) {
        return athlete.accuracy;
    }
    return athlete.total();
}

string metricField(int metric) {
    if (metric == SPEED) {
        return "speed";
    }
    if (metric == AGILITY) {
        return "agility";
    }
    return "accuracy";
}

Athlete *findAthlete(Store &store, int athleteId) {
    for (size_t index = 0; index < store.athletes.size(); index += 1) {
        if (store.athletes[index].id == athleteId) {
            return &store.athletes[index];
        }
    }
    return nullptr;
}

const Athlete *findAthlete(const Store &store, int athleteId) {
    for (size_t index = 0; index < store.athletes.size(); index += 1) {
        if (store.athletes[index].id == athleteId) {
            return &store.athletes[index];
        }
    }
    return nullptr;
}

bool addAthleteRecord(Store &store, const Athlete &athlete) {
    if (store.athletes.size() >= static_cast<size_t>(CAPACITY)) {
        return false;
    }
    if (findAthlete(store, athlete.id) != nullptr) {
        return false;
    }
    store.athletes.push_back(athlete);
    return true;
}

bool removeAthleteRecord(Store &store, int athleteId) {
    for (size_t index = 0; index < store.athletes.size(); index += 1) {
        if (store.athletes[index].id == athleteId) {
            store.athletes.erase(store.athletes.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

bool restoreAthleteRecord(Store &store, const Athlete &athlete) {
    if (findAthlete(store, athlete.id) != nullptr) {
        return false;
    }
    store.athletes.push_back(athlete);
    return true;
}

Athlete *setAthleteMetric(Store &store, int athleteId, int metric, int value) {
    Athlete *athlete = findAthlete(store, athleteId);
    if (athlete == nullptr) {
        return nullptr;
    }
    if (metric == SPEED) {
        athlete->speed = value;
    } else if (metric == AGILITY) {
        athlete->agility = value;
    } else if (metric == ACCURACY) {
        athlete->accuracy = value;
    }
    return athlete;
}

vector<Athlete> allAthletes(const Store &store) {
    vector<Athlete> records = store.athletes;
    sort(records.begin(), records.end(), [](const Athlete &left, const Athlete &right) {
        return left.id < right.id;
    });
    return records;
}
