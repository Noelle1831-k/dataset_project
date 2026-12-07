#include "common.hpp"

#include <initializer_list>

using namespace std;
using namespace engine;

static bool has_keys(const Pairs &pairs, initializer_list<const char *> keys) {
    for (const char *key : keys) {
        if (pairs.find(key) == pairs.end()) {
            return false;
        }
    }
    return true;
}

OperationEngine::OperationEngine(Repository &repo, Journal &journal)
    : repo_(repo), journal_(journal) {}

void OperationEngine::record() {
    journal_.record(repo_);
}

vector<string> OperationEngine::handle_register(const string &rest) {
    Pairs pairs;
    try {
        pairs = split_pairs(rest);
    } catch (const EngineError &err) {
        return {"ERR " + err.code};
    }
    if (!has_keys(pairs, {"id", "title", "genre", "bpm"})) {
        return {"ERR MISSING_ARG"};
    }
    const string sid = pairs.at("id");
    const string title = pairs.at("title");
    const string genre = lower_text(pairs.at("genre"));
    if (!is_valid_id(sid)) {
        return {"ERR BAD_ID"};
    }
    if (!is_valid_title(title)) {
        return {"ERR BAD_TITLE"};
    }
    if (!is_valid_genre(genre)) {
        return {"ERR BAD_GENRE"};
    }
    i64 bpm = 0;
    if (decode_int(pairs.at("bpm"), bpm) != Status::Ok || !is_valid_bpm(bpm)) {
        return {"ERR BAD_BPM"};
    }
    if (repo_.find(sid) != nullptr) {
        return {"ERR DUP_ID"};
    }
    record();
    repo_.add(make_song(sid, title, genre, bpm));
    return {"OK REGISTERED " + sid};
}

vector<string> OperationEngine::handle_line(const string &rest) {
    Pair head;
    try {
        head = take_pair(rest);
    } catch (const EngineError &err) {
        return {"ERR " + err.code};
    }
    if (head.key != "id") {
        return {"ERR BAD_ARG"};
    }
    if (head.rest.size() < 5 || head.rest.compare(0, 5, "text=") != 0) {
        return {"ERR MISSING_ARG"};
    }
    vector<string> tokens;
    i64 letters = 0;
    tokenize_words(head.rest.substr(5), tokens, letters);
    if (tokens.empty()) {
        return {"ERR BAD_TEXT"};
    }
    Song *song = repo_.find(head.value);
    if (song == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    record();
    append_line(*song, tokens, letters);
    return {"OK LINE " + song->sid + " lines=" + to_string(song->lines) +
            " words=" + to_string(song->words)};
}

vector<string> OperationEngine::handle_update(const string &rest) {
    Pairs pairs;
    try {
        pairs = split_pairs(rest);
    } catch (const EngineError &err) {
        return {"ERR " + err.code};
    }
    if (!has_keys(pairs, {"id", "field", "value"})) {
        return {"ERR MISSING_ARG"};
    }
    const string sid = pairs.at("id");
    const string field = lower_text(pairs.at("field"));
    const string value = pairs.at("value");
    if (find(UPDATE_FIELDS.begin(), UPDATE_FIELDS.end(), field) == UPDATE_FIELDS.end()) {
        return {"ERR BAD_FIELD"};
    }
    if (field == "title" && !is_valid_title(value)) {
        return {"ERR BAD_TITLE"};
    }
    if (field == "genre" && !is_valid_genre(lower_text(value))) {
        return {"ERR BAD_GENRE"};
    }
    string status;
    if (field == "status") {
        status = upper_text(value);
        if (!is_valid_status(status)) {
            return {"ERR BAD_STATUS"};
        }
    }
    i64 number = 0;
    if (field == "bpm" &&
        (decode_int(value, number) != Status::Ok || !is_valid_bpm(number))) {
        return {"ERR BAD_BPM"};
    }
    Song *song = repo_.find(sid);
    if (song == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    record();
    string applied = value;
    if (field == "title") {
        song->title = value;
    } else if (field == "genre") {
        song->genre = lower_text(value);
        applied = song->genre;
    } else if (field == "status") {
        song->status = status;
        applied = status;
    } else {
        song->bpm = number;
        applied = to_string(number);
    }
    return {"OK UPDATED " + sid + " " + field + "=" + applied};
}

vector<string> OperationEngine::handle_remove(const string &rest) {
    Pairs pairs;
    try {
        pairs = split_pairs(rest);
    } catch (const EngineError &err) {
        return {"ERR " + err.code};
    }
    if (pairs.find("id") == pairs.end()) {
        return {"ERR MISSING_ARG"};
    }
    const string sid = pairs.at("id");
    if (repo_.find(sid) == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    record();
    repo_.remove(sid);
    return {"OK REMOVED " + sid};
}

vector<string> OperationEngine::handle_report(const string &rest) {
    Pairs pairs;
    try {
        pairs = split_pairs(rest);
    } catch (const EngineError &err) {
        return {"ERR " + err.code};
    }
    if (pairs.find("id") == pairs.end()) {
        return {"ERR MISSING_ARG"};
    }
    const Song *song = repo_.find(pairs.at("id"));
    if (song == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    return {render_report(*song)};
}

vector<string> OperationEngine::handle_rollback(const string &rest) {
    Pairs pairs;
    try {
        pairs = split_pairs(rest);
    } catch (const EngineError &err) {
        return {"ERR " + err.code};
    }
    if (pairs.find("steps") == pairs.end()) {
        return {"ERR MISSING_ARG"};
    }
    i64 steps = 0;
    if (decode_int(pairs.at("steps"), steps) != Status::Ok) {
        return {"ERR BAD_ARG"};
    }
    if (steps < 0) {
        return {"ERR BAD_ARG"};
    }
    if (steps > 0) {
        Repository state;
        if (!journal_.rollback(static_cast<size_t>(steps), state)) {
            return {"ERR ROLLBACK_RANGE"};
        }
        repo_ = std::move(state);
    }
    return {"OK ROLLBACK steps=" + to_string(steps) + " songs=" +
            to_string(repo_.count()) + " journal=" + to_string(journal_.depth())};
}
