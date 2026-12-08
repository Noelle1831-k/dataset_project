#include "common.hpp"
using namespace std;
using namespace engine;

static bool decode(const vector<string> &tokens, const vector<string> &wanted, FieldSet &fields) {
    if (!parseFields(tokens, fields)) {
        return false;
    }
    return exactFields(fields, wanted);
}

static vector<string> fail(Status status) {
    return {"ERR " + statusCode(status)};
}

vector<string> Engine::registerRun(const vector<string> &tokens) {
    FieldSet fields;
    if (!decode(tokens, {"driver", "car", "speed", "angle", "combo"}, fields)) {
        return {"ERR ARG"};
    }
    string driver;
    i64 speed = 0;
    i64 angle = 0;
    i64 combo = 0;
    const bool parsed = parseWord(fields.values.at("driver"), driver) &&
        parseIntStrict(fields.values.at("speed"), 0, 300, speed) &&
        parseIntStrict(fields.values.at("angle"), 0, 90, angle) &&
        parseIntStrict(fields.values.at("combo"), 1, 20, combo);
    if (!parsed || !validCar(fields.values.at("car"))) {
        return fail(Status::BadArg);
    }
    if (registry.contains(driver)) {
        return {"ERR DUPLICATE"};
    }
    const Run run = buildRun(driver, fields.values.at("car"), speed, angle, combo);
    journal.record("REGISTER", registry);
    registry.put(run);
    return {"OK REGISTER driver=" + run.driver + " car=" + run.car +
            " score=" + to_string(run.score) + " class=" + run.grade};
}

vector<string> Engine::updateRun(const vector<string> &tokens) {
    FieldSet fields;
    if (!decode(tokens, {"driver", "speed", "angle", "combo"}, fields)) {
        return {"ERR ARG"};
    }
    string driver;
    i64 speed = 0;
    i64 angle = 0;
    i64 combo = 0;
    const bool parsed = parseWord(fields.values.at("driver"), driver) &&
        parseIntStrict(fields.values.at("speed"), 0, 300, speed) &&
        parseIntStrict(fields.values.at("angle"), 0, 90, angle) &&
        parseIntStrict(fields.values.at("combo"), 1, 20, combo);
    if (!parsed) {
        return fail(Status::BadArg);
    }
    const Run *old = registry.find(driver);
    if (old == nullptr) {
        return fail(Status::NotFound);
    }
    const string car = old->car;
    journal.record("UPDATE", registry);
    const Run run = buildRun(driver, car, speed, angle, combo);
    registry.put(run);
    return {"OK UPDATE driver=" + run.driver + " score=" + to_string(run.score) +
            " class=" + run.grade};
}

vector<string> Engine::removeRun(const vector<string> &tokens) {
    FieldSet fields;
    if (!decode(tokens, {"driver"}, fields)) {
        return {"ERR ARG"};
    }
    string driver;
    if (!parseWord(fields.values.at("driver"), driver)) {
        return fail(Status::BadArg);
    }
    if (!registry.contains(driver)) {
        return fail(Status::NotFound);
    }
    journal.record("REMOVE", registry);
    registry.drop(driver);
    return {"OK REMOVE driver=" + driver};
}

vector<string> Engine::rollback(const vector<string> &tokens) {
    FieldSet fields;
    if (!decode(tokens, {"steps"}, fields)) {
        return {"ERR ARG"};
    }
    i64 steps = 0;
    if (!parseIntStrict(fields.values.at("steps"), 1, 50, steps)) {
        return fail(Status::BadArg);
    }
    if (journal.depth() == 0) {
        return fail(Status::Empty);
    }
    const int applied = journal.rollback(registry, static_cast<int>(steps));
    return {"OK ROLLBACK applied=" + to_string(applied) +
            " count=" + to_string(registry.count())};
}
