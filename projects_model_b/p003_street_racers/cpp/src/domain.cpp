#include "common.hpp"

using namespace std;
using namespace engine;

Racer engine::makeRacer(const string &rid, const string &crew,
                        const string &klass, int speed, int handling, int nitro) {
    Racer racer;
    racer.rid = rid;
    racer.crew = crew;
    racer.klass = klass;
    racer.speed = speed;
    racer.handling = handling;
    racer.nitro = nitro;
    return racer;
}

int engine::clampStat(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > 100) {
        return 100;
    }
    return value;
}

int engine::getStat(const Racer &racer, const string &stat) {
    if (stat == "speed") {
        return racer.speed;
    }
    if (stat == "handling") {
        return racer.handling;
    }
    return racer.nitro;
}

void engine::setStat(Racer &racer, const string &stat, int value) {
    if (stat == "speed") {
        racer.speed = value;
    } else if (stat == "handling") {
        racer.handling = value;
    } else {
        racer.nitro = value;
    }
    racer.version += 1;
}

bool engine::invariantsHold(const Racer &racer) {
    static const vector<string> classes = {"stock", "muscle", "tuner"};
    if (find(classes.begin(), classes.end(), racer.klass) == classes.end()) {
        return false;
    }
    if (racer.runs < 0 || racer.total < 0 || racer.busts < 0) {
        return false;
    }
    const vector<int> values = {racer.speed, racer.handling, racer.nitro};
    for (int value : values) {
        if (value < 0 || value > 100) {
            return false;
        }
    }
    return true;
}
