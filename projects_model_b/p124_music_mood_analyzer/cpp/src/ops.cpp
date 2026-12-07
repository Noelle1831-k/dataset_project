#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const vector<string> &register_keys() {
    static const vector<string> keys = {"id", "tempo", "key", "instr", "harm", "loud"};
    return keys;
}

const vector<string> &update_keys() {
    static const vector<string> keys = {"id", "tempo", "key", "instr", "harm", "loud"};
    return keys;
}

const vector<string> &mutable_fields() {
    static const vector<string> fields = {"tempo", "key", "instr", "harm", "loud"};
    return fields;
}

bool read_ident(const Args &args, string &out) {
    if (!has_key(args, "id")) {
        return false;
    }
    if (!validate_id(args.at("id"))) {
        return false;
    }
    out = args.at("id");
    return true;
}

}  // namespace

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::run(const string &verb, const vector<string> &tokens) {
    if (verb == "REGISTER") {
        return do_register(tokens);
    }
    if (verb == "UPDATE") {
        return do_update(tokens);
    }
    if (verb == "REMOVE") {
        return do_remove(tokens);
    }
    if (verb == "ROLLBACK") {
        return do_rollback(tokens);
    }
    return {"ERR SYNTAX"};
}

vector<string> OperationEngine::do_register(const vector<string> &tokens) {
    Args args;
    if (!to_pairs(tokens, args) || !reject_unknown(args, register_keys())) {
        return {"ERR SYNTAX"};
    }
    string ident;
    if (!read_ident(args, ident)) {
        return {"ERR ARG"};
    }
    IntField tempo = read_int(args, "tempo", TEMPO_MIN, TEMPO_MAX, true);
    TokenField key = read_token(args, "key", key_names(), true);
    IntField instr = read_int(args, "instr", BP_MIN, BP_MAX, true);
    IntField harm = read_int(args, "harm", BP_MIN, BP_MAX, true);
    IntField loud = read_int(args, "loud", BP_MIN, BP_MAX, true);
    if (!tempo.ok || !key.ok || !instr.ok || !harm.ok || !loud.ok) {
        return {"ERR ARG"};
    }
    Track track;
    Status status = build_track(ident, tempo.value, key.value, instr.value, harm.value,
                                loud.value, track);
    if (status != Status::Ok) {
        return {error_code(status)};
    }
    status = registry_.add(track);
    if (status == Status::Dup) {
        return {"ERR DUP"};
    }
    if (status == Status::Limit) {
        return {"ERR LIMIT"};
    }
    journal_.push(JournalKind::Register, ident, track);
    Profile profile = compute_profile(track);
    ostringstream line;
    line << "OK REGISTER " << ident << " " << descriptor_name(profile.descriptor)
         << " score=" << profile.score;
    return {line.str()};
}

vector<string> OperationEngine::do_update(const vector<string> &tokens) {
    Args args;
    if (!to_pairs(tokens, args) || !reject_unknown(args, update_keys())) {
        return {"ERR SYNTAX"};
    }
    string ident;
    if (!read_ident(args, ident)) {
        return {"ERR ARG"};
    }
    std::size_t present = 0;
    for (const string &field : mutable_fields()) {
        if (has_key(args, field)) {
            present += 1;
        }
    }
    if (present == 0) {
        return {"ERR ARG"};
    }
    IntField tempo = read_int(args, "tempo", TEMPO_MIN, TEMPO_MAX, false);
    TokenField key = read_token(args, "key", key_names(), false);
    IntField instr = read_int(args, "instr", BP_MIN, BP_MAX, false);
    IntField harm = read_int(args, "harm", BP_MIN, BP_MAX, false);
    IntField loud = read_int(args, "loud", BP_MIN, BP_MAX, false);
    if (!tempo.ok || !key.ok || !instr.ok || !harm.ok || !loud.ok) {
        return {"ERR ARG"};
    }
    const Track *track = registry_.get(ident);
    if (track == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    i64 next_tempo = has_key(args, "tempo") ? tempo.value : track->tempo;
    string next_key = has_key(args, "key") ? key.value : track->key;
    i64 next_instr = has_key(args, "instr") ? instr.value : track->instr;
    i64 next_harm = has_key(args, "harm") ? harm.value : track->harm;
    i64 next_loud = has_key(args, "loud") ? loud.value : track->loud;
    Track fresh;
    Status status = build_track(ident, next_tempo, next_key, next_instr, next_harm,
                                next_loud, fresh);
    if (status != Status::Ok) {
        return {error_code(status)};
    }
    journal_.push(JournalKind::Update, ident, *track);
    registry_.put(fresh);
    Profile profile = compute_profile(fresh);
    ostringstream line;
    line << "OK UPDATE " << ident << " " << descriptor_name(profile.descriptor)
         << " score=" << profile.score;
    return {line.str()};
}

vector<string> OperationEngine::do_remove(const vector<string> &tokens) {
    Args args;
    if (!to_pairs(tokens, args) || !reject_unknown(args, {"id"})) {
        return {"ERR SYNTAX"};
    }
    string ident;
    if (!read_ident(args, ident)) {
        return {"ERR ARG"};
    }
    const Track *track = registry_.get(ident);
    if (track == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    journal_.push(JournalKind::Remove, ident, *track);
    registry_.remove(ident);
    return {"OK REMOVE " + ident};
}

vector<string> OperationEngine::do_rollback(const vector<string> &tokens) {
    Args args;
    if (!to_pairs(tokens, args) || !reject_unknown(args, {"steps"})) {
        return {"ERR SYNTAX"};
    }
    IntField steps = read_int(args, "steps", 1, 64, false);
    if (!steps.ok) {
        return {"ERR ARG"};
    }
    i64 count = has_key(args, "steps") ? steps.value : 1;
    if (journal_.empty()) {
        return {"ERR EMPTY"};
    }
    i64 applied = 0;
    while (applied < count) {
        JournalEntry entry;
        if (!journal_.pop(entry)) {
            break;
        }
        if (entry.kind == JournalKind::Register) {
            registry_.remove(entry.ident);
        } else {
            registry_.put(entry.snapshot);
        }
        registry_.note_rollback();
        applied += 1;
    }
    ostringstream line;
    line << "OK ROLLBACK applied=" << applied << " remaining=" << journal_.size();
    return {line.str()};
}

}  // namespace engine
