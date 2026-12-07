#include "app.hpp"

namespace drift {

long long scoreAngles(const Car &car, const std::vector<int> &angles, int trackGrip, int difficulty) {
    long long total = 0;
    int combo = 0;
    int previousDirection = 0;
    for (int angle : angles) {
        int magnitude = 0;
        int direction = 1;
        if (angle < 0) {
            magnitude = -angle;
            direction = -1;
        } else {
            magnitude = angle;
        }
        const long long base = magnitude * 120LL;
        const long long control = car.grip * 2LL + car.power / 2;
        const long long weightCost = car.weight * magnitude / 800LL;
        const long long boost = trackGrip * magnitude / 1000LL + difficulty * magnitude * 2LL;
        long long corner = base + control + boost - weightCost;
        if (magnitude > car.grip) {
            corner = corner * 3 / 4;
        } else {
            corner += 40;
        }
        if (direction == previousDirection) {
            combo += 1;
            if (combo > 4) {
                combo = 4;
            }
        } else {
            combo = 1;
        }
        corner *= combo;
        if (magnitude >= 120) {
            corner += 300;
        } else if (magnitude >= 70) {
            corner += 150;
        } else {
            corner += 50;
        }
        total += corner;
        previousDirection = direction;
    }
    if (angles.size() >= 3) {
        total += 250LL * static_cast<long long>(angles.size());
    }
    return total;
}

std::string addCar(Session &session, const std::string &carId, int power, int grip, int weight) {
    if (session.cars.find(carId) != session.cars.end()) {
        return "ERR DUP_CAR";
    }
    if (static_cast<int>(session.cars.size()) >= MAX_CARS) {
        return "ERR LIMIT";
    }
    Car car{carId, power, grip, weight};
    putCar(session, car);
    recordAdd(session, carId);
    return "OK ADD " + carId;
}

std::string tuneCar(Session &session, const std::string &carId, int power, int grip, int weight) {
    Car *car = getCar(session, carId);
    if (car == nullptr) {
        return "ERR NO_CAR";
    }
    const Car oldCar = *car;
    car->power = power;
    car->grip = grip;
    car->weight = weight;
    recordTune(session, carId, oldCar);
    return "OK TUNE " + carId;
}

std::string deleteCar(Session &session, const std::string &carId) {
    Car car{"", 0, 0, 0};
    std::vector<Run> removed;
    if (!removeCar(session, carId, car, removed)) {
        return "ERR NO_CAR";
    }
    recordDelete(session, carId, car, removed);
    return "OK DEL " + carId;
}

std::string runDrift(Session &session, const std::string &runId, const std::string &carId, const std::vector<int> &angles) {
    if (findRun(session, runId) != nullptr) {
        return "ERR DUP_RUN";
    }
    Car *car = getCar(session, carId);
    if (car == nullptr) {
        return "ERR NO_CAR";
    }
    const long long score = scoreAngles(*car, angles, session.trackGrip, session.difficulty);
    Run run{runId, carId, score};
    if (!addRun(session, run)) {
        return "ERR LIMIT";
    }
    recordRun(session, runId);
    return "OK RUN " + runId + " " + std::to_string(score);
}

}  // namespace drift
