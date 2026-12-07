#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
void commit(Engine &engine) {
    engine.registry.advance();
    engine.journal.capture(engine.registry);
}
}

vector<string> engine::opsRegister(Engine &engine, const Parsed &parsed) {
    lexRequire(parsed, {"user", "bed", "wake", "goal"}, {"user", "bed", "wake", "goal"});
    const string uid = lexUser(parsed.pairs.at("user"));
    if (engine.registry.find(uid) != nullptr) throw ProtoError("ERR EXISTS");
    const int bed = domDecodeHhmm(parsed.pairs.at("bed"));
    const int wake = domDecodeHhmm(parsed.pairs.at("wake"));
    const int goal = static_cast<int>(lexRangeInt(parsed.pairs.at("goal"), MIN_GOAL, MAX_GOAL));
    engine.registry.addUser(domUser(uid, bed, wake, goal));
    commit(engine);
    return {"OK REGISTER user=" + uid};
}

vector<string> engine::opsLog(Engine &engine, const Parsed &parsed) {
    lexRequire(parsed, {"user", "date", "quality", "caffeine", "exercise"},
               {"user", "date", "quality", "caffeine", "exercise"});
    const string uid = lexUser(parsed.pairs.at("user"));
    User *user = engine.registry.find(uid);
    if (user == nullptr) throw ProtoError("ERR NOT_FOUND");
    const int date = domValidateDate(parsed.pairs.at("date"));
    const int quality = static_cast<int>(lexRangeInt(parsed.pairs.at("quality"), 0, 100));
    const int caffeine = static_cast<int>(lexRangeInt(parsed.pairs.at("caffeine"), 0, 10));
    const int exercise = static_cast<int>(lexRangeInt(parsed.pairs.at("exercise"), 0, 10));
    engine.registry.addLog(domLog(uid, date, quality, caffeine, exercise));
    commit(engine);
    return {"OK LOG user=" + uid + " quality=" + to_string(quality) +
            " score=" + to_string(domScore(*user))};
}

vector<string> engine::opsUpdate(Engine &engine, const Parsed &parsed) {
    lexRequire(parsed, {"user"}, {"user", "bed", "wake", "goal"});
    const string uid = lexUser(parsed.pairs.at("user"));
    vector<string> fields;
    for (const string &field : {"bed", "wake", "goal"}) {
        if (parsed.has(field)) fields.push_back(field);
    }
    if (fields.size() != 1) throw ProtoError("ERR SYNTAX");
    User *user = engine.registry.find(uid);
    if (user == nullptr) throw ProtoError("ERR NOT_FOUND");
    const string &field = fields.front();
    const int value = field == "goal"
        ? static_cast<int>(lexRangeInt(parsed.pairs.at(field), MIN_GOAL, MAX_GOAL))
        : domDecodeHhmm(parsed.pairs.at(field));
    if (field == "bed") user->bed = value;
    else if (field == "wake") user->wake = value;
    else user->goal = value;
    commit(engine);
    const string shown = field == "goal" ? to_string(value) : domEncodeHhmm(value);
    return {"OK UPDATE user=" + uid + " " + field + "=" + shown};
}

vector<string> engine::opsRemove(Engine &engine, const Parsed &parsed) {
    lexRequire(parsed, {"user"}, {"user"});
    const string uid = lexUser(parsed.pairs.at("user"));
    if (!engine.registry.removeUser(uid)) throw ProtoError("ERR NOT_FOUND");
    commit(engine);
    return {"OK REMOVE user=" + uid};
}

vector<string> engine::opsRollback(Engine &engine, const Parsed &parsed) {
    lexRequire(parsed, {"steps"}, {"steps"});
    const i64 steps = lexDecodeInt(parsed.pairs.at("steps"));
    if (steps < 1) throw ProtoError("ERR ROLLBACK");
    const i64 version = engine.journal.rollback(engine.registry, steps);
    return {"OK ROLLBACK version=" + to_string(version)};
}
