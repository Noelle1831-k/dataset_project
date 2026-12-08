#include "common.hpp"

using namespace std;

namespace engine {
namespace {

vector<string> fail(const string &code) {
    return vector<string>{"ERR " + code};
}

bool has_key(const map<string, string> &pairs, const string &key) {
    return pairs.find(key) != pairs.end();
}

}  // namespace

vector<string> OperationEngine::create(const map<string, string> &pairs) {
    vector<string> allowed = {"id", "board", "players", "difficulty", "resources"};
    if (!no_extra_keys(pairs, allowed) || !has_key(pairs, "id")) {
        return fail("ARG");
    }
    string cid = pairs.at("id");
    if (!pattern_id(cid, 16)) {
        return fail("ARG");
    }
    string board;
    string code;
    if (!word_field(pairs, "board", kBoards, board, code)) {
        return fail(code);
    }
    i64 players = 0;
    if (!int_field(pairs, "players", 2, 6, players, code)) {
        return fail(code);
    }
    i64 difficulty = 0;
    if (!int_field(pairs, "difficulty", 1, 5, difficulty, code)) {
        return fail(code);
    }
    i64 resources = 0;
    if (!int_field(pairs, "resources", 0, 9999, resources, code)) {
        return fail(code);
    }
    if (registry.has(cid)) {
        return fail("DUPLICATE");
    }
    journal.record(registry.snapshot());
    Challenge challenge{cid, board, players, difficulty, resources, {}};
    registry.add(challenge);
    i64 value = score_of(challenge);
    return vector<string>{"OK CREATE id=" + cid + " score=" + to_string(value) +
                          " tier=" + tier_of(value)};
}

vector<string> OperationEngine::config(const map<string, string> &pairs) {
    vector<string> allowed = {"id", "key", "value"};
    if (!no_extra_keys(pairs, allowed) || !has_key(pairs, "id")) {
        return fail("ARG");
    }
    string cid = pairs.at("id");
    if (!pattern_id(cid, 16)) {
        return fail("ARG");
    }
    string key;
    string code;
    if (!word_field(pairs, "key", {"board", "players", "difficulty", "resources"},
                    key, code)) {
        return fail(code);
    }
    i64 number = 0;
    string text;
    if (key == "board") {
        if (!word_field(pairs, "value", kBoards, text, code)) {
            return fail(code);
        }
    } else {
        i64 low = 0;
        i64 high = 9999;
        if (key == "players") {
            low = 2;
            high = 6;
        } else if (key == "difficulty") {
            low = 1;
            high = 5;
        }
        if (!int_field(pairs, "value", low, high, number, code)) {
            return fail(code);
        }
    }
    Challenge *challenge = registry.get(cid);
    if (challenge == nullptr) {
        return fail("NOT_FOUND");
    }
    journal.record(registry.snapshot());
    set_config(*challenge, key, number, text);
    i64 rev = registry.bump();
    return vector<string>{"OK CONFIG id=" + cid + " rev=" + to_string(rev)};
}

vector<string> OperationEngine::mission(const map<string, string> &pairs) {
    vector<string> allowed = {"id", "name", "target", "type"};
    if (!no_extra_keys(pairs, allowed) || !has_key(pairs, "id")) {
        return fail("ARG");
    }
    string cid = pairs.at("id");
    if (!pattern_id(cid, 16) || !has_key(pairs, "name")) {
        return fail("ARG");
    }
    string name = pairs.at("name");
    if (!pattern_id(name, 12)) {
        return fail("ARG");
    }
    i64 target = 0;
    string code;
    if (!int_field(pairs, "target", 1, 99, target, code)) {
        return fail(code);
    }
    string kind = "CONQUER";
    if (!word_field(pairs, "type", kKinds, kind, code, false)) {
        return fail(code);
    }
    Challenge *challenge = registry.get(cid);
    if (challenge == nullptr) {
        return fail("NOT_FOUND");
    }
    if (mission_count(*challenge) >= 8) {
        return fail("LIMIT");
    }
    for (const Mission &existing : challenge->missions) {
        if (existing.name == name) {
            return fail("DUPLICATE");
        }
    }
    journal.record(registry.snapshot());
    Status attached = attach_mission(*challenge, name, kind, target);
    if (attached != Status::Ok) {
        return fail(status_text(attached));
    }
    registry.bump();
    return vector<string>{"OK MISSION id=" + cid + " missions=" +
                          to_string(mission_count(*challenge)) + " targets=" +
                          to_string(mission_targets(*challenge))};
}

vector<string> OperationEngine::score(const map<string, string> &pairs) {
    if (!no_extra_keys(pairs, {"id"}) || !has_key(pairs, "id")) {
        return fail("ARG");
    }
    string cid = pairs.at("id");
    if (!pattern_id(cid, 16)) {
        return fail("ARG");
    }
    const Challenge *challenge = registry.get(cid);
    if (challenge == nullptr) {
        return fail("NOT_FOUND");
    }
    i64 value = score_of(*challenge);
    return vector<string>{"OK SCORE id=" + cid + " score=" + to_string(value) +
                          " tier=" + tier_of(value) + " alerts=" + alerts_of(*challenge)};
}

vector<string> OperationEngine::rollback(const map<string, string> &pairs) {
    if (!no_extra_keys(pairs, {"n"}) || !has_key(pairs, "n")) {
        return fail("ARG");
    }
    i64 steps = 0;
    string code;
    if (!int_field(pairs, "n", 1, 200, steps, code)) {
        return fail(code);
    }
    Snapshot target;
    Status undone = journal.undo(static_cast<int>(steps), target);
    if (undone != Status::Ok) {
        return fail(status_text(undone));
    }
    registry.restore(target);
    return vector<string>{"OK ROLLBACK restored=" + to_string(steps) + " rev=" +
                          to_string(registry.rev)};
}

}  // namespace engine
