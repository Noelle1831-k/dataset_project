#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry& registryRef, Journal& journalRef)
    : registry(&registryRef), journal(&journalRef) {}

static bool decode_fields(const vector<string>& tokens, const vector<string>& required,
                          const vector<string>& optional, Fields& fields) {
    if (!lex_split_fields(tokens, fields)) {
        return false;
    }
    return lex_require_keys(fields, required, optional);
}

string OperationEngine::define(const vector<string>& tokens) {
    Fields fields;
    if (!decode_fields(tokens, {"id", "name", "root", "octaves"}, {}, fields)) {
        return "ERR BAD_ARGS";
    }
    const string& sid = fields["id"];
    const string& name = fields["name"];
    if (!lex_valid_token(sid, 16, "") || !lex_valid_token(name, 24, "")) {
        return "ERR BAD_VALUE";
    }
    i64 root = 0;
    i64 octaves = 0;
    if (!lex_bounded(fields["root"], 0, 127, root)
        || !lex_bounded(fields["octaves"], 1, 8, octaves)) {
        return "ERR BAD_VALUE";
    }
    if (registry->has(sid)) {
        return "ERR DUPLICATE id=" + sid;
    }
    Scale scale;
    if (dom_make_scale(sid, name, static_cast<int>(root), static_cast<int>(octaves), scale)
        != Status::Ok || !registry->add(scale)) {
        return "ERR BAD_VALUE";
    }
    return "OK DEFINE id=" + sid + " name=" + name + " root=" + to_string(root)
        + " octaves=" + to_string(octaves);
}

string OperationEngine::add(const vector<string>& tokens) {
    Fields fields;
    if (!decode_fields(tokens, {"id", "pitch"}, {"label"}, fields)) {
        return "ERR BAD_ARGS";
    }
    const string& sid = fields["id"];
    i64 pitch = 0;
    if (!lex_valid_token(sid, 16, "") || !lex_bounded(fields["pitch"], 0, 127, pitch)) {
        return "ERR BAD_VALUE";
    }
    Scale* scale = registry->get(sid);
    if (scale == nullptr) {
        return "ERR NOT_FOUND id=" + sid;
    }
    string label;
    auto labelIt = fields.find("label");
    if (labelIt != fields.end()) {
        if (!lex_valid_token(labelIt->second, 8, "#")) {
            return "ERR BAD_VALUE";
        }
        label = labelIt->second;
    } else {
        label = dom_note_label(static_cast<int>(pitch));
    }
    if (scale->pitches.count(static_cast<int>(pitch)) != 0) {
        return "ERR DUPLICATE id=" + sid + " pitch=" + to_string(pitch);
    }
    if (!dom_can_add(*scale, static_cast<int>(pitch))) {
        return "ERR BAD_VALUE";
    }
    journal->record(sid, dom_snapshot(*scale));
    scale->pitches[static_cast<int>(pitch)] = label;
    ++scale->version;
    return "OK ADD id=" + sid + " pitch=" + to_string(pitch) + " label=" + label
        + " count=" + to_string(scale->pitches.size());
}

string OperationEngine::remove(const vector<string>& tokens) {
    Fields fields;
    if (!decode_fields(tokens, {"id", "pitch"}, {}, fields)) {
        return "ERR BAD_ARGS";
    }
    const string& sid = fields["id"];
    i64 pitch = 0;
    if (!lex_valid_token(sid, 16, "") || !lex_bounded(fields["pitch"], 0, 127, pitch)) {
        return "ERR BAD_VALUE";
    }
    Scale* scale = registry->get(sid);
    if (scale == nullptr) {
        return "ERR NOT_FOUND id=" + sid;
    }
    if (scale->pitches.count(static_cast<int>(pitch)) == 0) {
        return "ERR NOT_FOUND id=" + sid + " pitch=" + to_string(pitch);
    }
    journal->record(sid, dom_snapshot(*scale));
    scale->pitches.erase(static_cast<int>(pitch));
    ++scale->version;
    return "OK REMOVE id=" + sid + " pitch=" + to_string(pitch)
        + " count=" + to_string(scale->pitches.size());
}

string OperationEngine::rollback(const vector<string>& tokens) {
    Fields fields;
    if (!decode_fields(tokens, {"id"}, {}, fields)) {
        return "ERR BAD_ARGS";
    }
    const string& sid = fields["id"];
    if (!lex_valid_token(sid, 16, "")) {
        return "ERR BAD_VALUE";
    }
    Scale* scale = registry->get(sid);
    if (scale == nullptr) {
        return "ERR NOT_FOUND id=" + sid;
    }
    int count = 0;
    if (!journal->rollback(*scale, count)) {
        return "ERR EMPTY id=" + sid;
    }
    return "OK ROLLBACK id=" + sid + " count=" + to_string(count);
}
