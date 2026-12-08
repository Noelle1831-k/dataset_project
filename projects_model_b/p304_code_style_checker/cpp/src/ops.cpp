#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {
}

string OperationEngine::checkpoint() {
    return journal_.capture(registry_.capture());
}

vector<string> OperationEngine::register_file(const vector<string> &tokens) {
    if (tokens.size() != 5) {
        return {"ERR ARG_COUNT"};
    }
    DecodedText id = lex_decode_id(tokens[1]);
    if (!id.error.empty()) {
        return {"ERR " + id.error};
    }
    DecodedText path = lex_decode_path(tokens[2]);
    if (!path.error.empty()) {
        return {"ERR " + path.error};
    }
    DecodedText lang = lex_decode_lang(tokens[3]);
    if (!lang.error.empty()) {
        return {"ERR " + lang.error};
    }
    DecodedInt lines = lex_decode_int(tokens[4], 1, 1000000);
    if (!lines.error.empty()) {
        return {"ERR " + lines.error};
    }
    if (registry_.get(id.value) != nullptr) {
        return {"ERR DUPLICATE"};
    }
    checkpoint();
    registry_.add(dom_make_record(id.value, path.value, lang.value, lines.value));
    return {"OK REGISTER id=" + id.value + " path=" + path.value + " lang="
            + lang.value + " lines=" + to_string(lines.value)};
}

vector<string> OperationEngine::audit_file(const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return {"ERR ARG_COUNT"};
    }
    DecodedText id = lex_decode_id(tokens[1]);
    if (!id.error.empty()) {
        return {"ERR " + id.error};
    }
    FileRecord *record = registry_.get(id.value);
    if (record == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    vector<i64> counts;
    for (size_t index = 2; index < tokens.size(); ++index) {
        DecodedInt decoded = lex_decode_int(tokens[index], 0, 1000000);
        if (!decoded.error.empty()) {
            return {"ERR " + decoded.error};
        }
        counts.push_back(decoded.value);
    }
    checkpoint();
    dom_apply_audit(*record, counts);
    return {"OK AUDIT id=" + id.value + " score=" + to_string(record->score)
            + " grade=" + record->grade + " status=" + record->status};
}

vector<string> OperationEngine::remove_file(const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR ARG_COUNT"};
    }
    DecodedText id = lex_decode_id(tokens[1]);
    if (!id.error.empty()) {
        return {"ERR " + id.error};
    }
    if (registry_.get(id.value) == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    checkpoint();
    registry_.remove(id.value);
    return {"OK REMOVE id=" + id.value};
}

vector<string> OperationEngine::rollback(const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR ARG_COUNT"};
    }
    const RegistryState *found = journal_.restore(tokens[1]);
    if (found == nullptr) {
        return {"ERR SNAPSHOT"};
    }
    RegistryState state = *found;
    checkpoint();
    registry_.restore(state);
    return {"OK ROLLBACK snapshot=" + tokens[1] + " files=" + to_string(registry_.count())};
}
