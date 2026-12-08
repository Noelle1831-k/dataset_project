#include "common.hpp"
using namespace std;
using namespace engine;

static const map<string, i64> CAR_BONUS = {{"ae86", 8}, {"s15", 6}, {"rx7", 10}};

bool engine::validCar(const string &car) {
    return CAR_BONUS.count(car) > 0;
}

i64 engine::computeScore(const string &car, i64 speed, i64 angle, i64 combo) {
    return speed * angle * combo + CAR_BONUS.at(car) * 10 + combo * 25;
}

string engine::classify(i64 score, i64 combo) {
    if (combo >= 5 && score >= 15000) {
        return "LEGEND";
    }
    if (score >= 8000) {
        return "PRO";
    }
    return "ROOKIE";
}

Run engine::buildRun(const string &driver, const string &car, i64 speed, i64 angle, i64 combo) {
    Run run;
    run.driver = driver;
    run.car = car;
    run.speed = speed;
    run.angle = angle;
    run.combo = combo;
    run.score = computeScore(car, speed, angle, combo);
    run.grade = classify(run.score, combo);
    return run;
}

string engine::statusCode(Status status) {
    if (status == Status::BadArg) {
        return "BAD_ARG";
    }
    if (status == Status::NotFound) {
        return "NOT_FOUND";
    }
    if (status == Status::Empty) {
        return "EMPTY";
    }
    return "OK";
}
