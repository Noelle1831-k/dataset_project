#include "app.hpp"

namespace drift {

Session newSession(int trackGrip, int difficulty) {
    Session session;
    session.trackGrip = trackGrip;
    session.difficulty = difficulty;
    session.initialized = true;
    return session;
}

Car *getCar(Session &session, const std::string &carId) {
    auto found = session.cars.find(carId);
    if (found == session.cars.end()) {
        return nullptr;
    }
    return &found->second;
}

void putCar(Session &session, const Car &car) {
    session.cars[car.id] = car;
}

bool removeCar(Session &session, const std::string &carId, Car &removedCar, std::vector<Run> &removedRuns) {
    auto found = session.cars.find(carId);
    if (found == session.cars.end()) {
        return false;
    }
    removedCar = found->second;
    session.cars.erase(found);
    removedRuns.clear();
    std::vector<Run> kept;
    for (const Run &run : session.runs) {
        if (run.carId == carId) {
            removedRuns.push_back(run);
        } else {
            kept.push_back(run);
        }
    }
    session.runs = kept;
    return true;
}

void restoreCar(Session &session, const Car &car, const std::vector<Run> &runs) {
    putCar(session, car);
    for (const Run &run : runs) {
        session.runs.push_back(run);
    }
}

Run *findRun(Session &session, const std::string &runId) {
    for (Run &run : session.runs) {
        if (run.runId == runId) {
            return &run;
        }
    }
    return nullptr;
}

bool addRun(Session &session, const Run &run) {
    if (static_cast<int>(session.runs.size()) >= MAX_RUNS) {
        return false;
    }
    session.runs.push_back(run);
    return true;
}

bool removeRun(Session &session, const std::string &runId) {
    for (auto it = session.runs.begin(); it != session.runs.end(); ++it) {
        if (it->runId == runId) {
            session.runs.erase(it);
            return true;
        }
    }
    return false;
}

}  // namespace drift
