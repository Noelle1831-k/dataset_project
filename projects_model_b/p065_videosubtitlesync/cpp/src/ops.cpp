#include "common.hpp"
using namespace std;
using namespace engine;

static bool contains_key(const vector<Pair> &pairs, const string &key) {
    for (const Pair &pair : pairs) {
        if (pair.key == key) return true;
    }
    return false;
}

static string unknown_key(const vector<Pair> &pairs, const vector<string> &allowed) {
    for (const Pair &pair : pairs) {
        if (find(allowed.begin(), allowed.end(), pair.key) == allowed.end()) {
            return "UNKNOWN_KEY";
        }
    }
    return "";
}

static unordered_map<string, string> collect(const vector<Pair> &pairs) {
    unordered_map<string, string> args;
    for (const Pair &pair : pairs) args[pair.key] = pair.value;
    return args;
}

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::apply_field(Track &track, const string &key, const string &raw) {
    if (key == "lang") {
        TextResult parsed = decode_lang(raw);
        if (!parsed.ok) return parsed.error;
        track.lang = parsed.value;
        return "";
    }
    i64 low = 0;
    i64 high = 0;
    if (key == "cues") {
        low = 1;
        high = 50000;
    } else if (key == "offset") {
        low = -200000;
        high = 200000;
    } else {
        low = 0;
        high = 10000;
    }
    IntResult parsed = decode_int(raw, low, high);
    if (!parsed.ok) return parsed.error;
    if (key == "cues") track.cues = parsed.value;
    else if (key == "offset") track.offset = parsed.value;
    else track.confidence = parsed.value;
    return "";
}

CommandResult OperationEngine::register_track(const vector<Pair> &pairs) {
    string bad = unknown_key(pairs, {"id", "lang", "cues", "offset", "confidence"});
    if (!bad.empty()) return make_error(bad);
    if (pairs.size() < 5) return make_error("MISSING_ARG");
    if (pairs.size() > 5) return make_error("EXTRA_ARG");
    unordered_map<string, string> args = collect(pairs);
    TextResult id = decode_id(args["id"]);
    if (!id.ok) return make_error(id.error);
    TextResult lang = decode_lang(args["lang"]);
    if (!lang.ok) return make_error(lang.error);
    IntResult cues = decode_int(args["cues"], 1, 50000);
    if (!cues.ok) return make_error(cues.error);
    IntResult offset = decode_int(args["offset"], -200000, 200000);
    if (!offset.ok) return make_error(offset.error);
    IntResult confidence = decode_int(args["confidence"], 0, 10000);
    if (!confidence.ok) return make_error(confidence.error);
    if (registry_.exists(id.value)) return make_error("EXISTS");
    Track track{id.value, lang.value, cues.value, offset.value, confidence.value};
    journal_.record(registry_);
    registry_.add(track);
    string line = "OK REGISTER id=" + track.id + " score=" + to_string(compute_score(track))
        + " status=" + classify_status(track);
    return make_ok({line});
}

CommandResult OperationEngine::update_track(const vector<Pair> &pairs) {
    string bad = unknown_key(pairs, {"id", "lang", "cues", "offset", "confidence"});
    if (!bad.empty()) return make_error(bad);
    unordered_map<string, string> args = collect(pairs);
    if (!contains_key(pairs, "id") || pairs.size() == 1) return make_error("MISSING_ARG");
    TextResult id = decode_id(args["id"]);
    if (!id.ok) return make_error(id.error);
    Track *current = registry_.get(id.value);
    if (current == nullptr) return make_error("NOT_FOUND");
    Track updated = clone_track(*current);
    for (const string &field : {"lang", "cues", "offset", "confidence"}) {
        if (!contains_key(pairs, field)) continue;
        string error = apply_field(updated, field, args[field]);
        if (!error.empty()) return make_error(error);
    }
    journal_.record(registry_);
    registry_.put(updated);
    string line = "OK UPDATE id=" + updated.id + " score=" + to_string(compute_score(updated))
        + " status=" + classify_status(updated);
    return make_ok({line});
}

CommandResult OperationEngine::remove_track(const vector<Pair> &pairs) {
    string bad = unknown_key(pairs, {"id"});
    if (!bad.empty()) return make_error(bad);
    if (pairs.empty()) return make_error("MISSING_ARG");
    if (pairs.size() > 1) return make_error("EXTRA_ARG");
    TextResult id = decode_id(pairs[0].value);
    if (!id.ok) return make_error(id.error);
    if (!registry_.exists(id.value)) return make_error("NOT_FOUND");
    journal_.record(registry_);
    registry_.remove(id.value);
    string line = "OK REMOVE id=" + id.value + " remaining=" + to_string(registry_.count());
    return make_ok({line});
}

CommandResult OperationEngine::rollback(const vector<Pair> &pairs) {
    string bad = unknown_key(pairs, {"steps"});
    if (!bad.empty()) return make_error(bad);
    if (pairs.empty()) return make_error("MISSING_ARG");
    if (pairs.size() > 1) return make_error("EXTRA_ARG");
    IntResult steps = decode_int(pairs[0].value, 1, 50);
    if (!steps.ok) return make_error(steps.error);
    if (!journal_.can_rollback(steps.value)) return make_error("ROLLBACK_DEPTH");
    i64 count = journal_.rollback(registry_, steps.value);
    string line = "OK ROLLBACK steps=" + to_string(steps.value)
        + " tracks=" + to_string(count);
    return make_ok({line});
}

CommandResult OperationEngine::execute(const string &command, const vector<Pair> &pairs) {
    if (command == "REGISTER") return register_track(pairs);
    if (command == "UPDATE") return update_track(pairs);
    if (command == "REMOVE") return remove_track(pairs);
    return rollback(pairs);
}
