#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

bool OperationEngine::is_mutation(const string &command) const {
    return command == "REGISTER" || command == "UPDATE" || command == "REMOVE" ||
           command == "ROLLBACK";
}

OpResult OperationEngine::handle(const string &command, const vector<string> &tokens) {
    FieldMap fields = lex_parse_fields(tokens);
    if (!fields.syntax_ok) {
        return OpResult{false, dom_status_error(Status::Syntax)};
    }
    if (command == "REGISTER") {
        return apply_register(fields);
    }
    if (command == "UPDATE") {
        return apply_update(fields);
    }
    if (command == "REMOVE") {
        return apply_remove(fields);
    }
    if (command == "ROLLBACK") {
        return apply_rollback(fields);
    }
    return OpResult{false, dom_status_error(Status::Command)};
}

OpResult OperationEngine::apply_register(const FieldMap &fields) {
    if (!lex_exact_fields(fields, {"id", "start", "end", "score", "label"})) {
        return OpResult{false, dom_status_error(Status::BadArg)};
    }
    if (!lex_valid_ident(fields.text("id", ""), 32) ||
        !lex_valid_ident(fields.text("label", ""), 24)) {
        return OpResult{false, dom_status_error(Status::BadArg)};
    }
    i64 start = 0;
    i64 end = 0;
    i64 score = 0;
    if (!lex_parse_bounded(fields.text("start", ""), MIN_START, MAX_END, start) ||
        !lex_parse_bounded(fields.text("end", ""), MIN_START, MAX_END, end) ||
        !lex_parse_bounded(fields.text("score", ""), MIN_SCORE, MAX_SCORE, score)) {
        return OpResult{false, dom_status_error(Status::BadArg)};
    }
    Scene scene = dom_build_scene(fields.text("id", ""), start, end, score,
                                  fields.text("label", ""));
    if (dom_validate_scene(scene) != Status::Ok) {
        return OpResult{false, dom_status_error(Status::Range)};
    }
    if (registry_.get(scene.ident) != nullptr) {
        return OpResult{false, dom_status_error(Status::Duplicate)};
    }
    journal_.record("REGISTER", registry_);
    registry_.add(scene);
    return OpResult{true, met_render_scene("OK REGISTER", scene)};
}

OpResult OperationEngine::apply_update(const FieldMap &fields) {
    if (!lex_no_extra(fields, {"id", "start", "end", "score", "label"}) ||
        !fields.has("id") || fields.count() == 1) {
        return OpResult{false, dom_status_error(Status::BadArg)};
    }
    if (!lex_valid_ident(fields.text("id", ""), 32)) {
        return OpResult{false, dom_status_error(Status::BadArg)};
    }
    const Scene *found = registry_.get(fields.text("id", ""));
    if (found == nullptr) {
        return OpResult{false, dom_status_error(Status::NotFound)};
    }
    Scene old = *found;
    i64 start = old.start;
    i64 end = old.end;
    i64 score = old.score;
    string label = old.label;
    if (fields.has("start") &&
        !lex_parse_bounded(fields.text("start", ""), MIN_START, MAX_END, start)) {
        return OpResult{false, dom_status_error(Status::BadArg)};
    }
    if (fields.has("end") &&
        !lex_parse_bounded(fields.text("end", ""), MIN_START, MAX_END, end)) {
        return OpResult{false, dom_status_error(Status::BadArg)};
    }
    if (fields.has("score") &&
        !lex_parse_bounded(fields.text("score", ""), MIN_SCORE, MAX_SCORE, score)) {
        return OpResult{false, dom_status_error(Status::BadArg)};
    }
    if (fields.has("label")) {
        label = fields.text("label", "");
    }
    if (!lex_valid_ident(label, 24)) {
        return OpResult{false, dom_status_error(Status::BadArg)};
    }
    Scene scene = dom_build_scene(fields.text("id", ""), start, end, score, label);
    if (dom_validate_scene(scene) != Status::Ok) {
        return OpResult{false, dom_status_error(Status::Range)};
    }
    journal_.record("UPDATE", registry_);
    registry_.replace(scene);
    return OpResult{true, met_render_scene("OK UPDATE", scene)};
}

OpResult OperationEngine::apply_remove(const FieldMap &fields) {
    if (!lex_exact_fields(fields, {"id"}) || !lex_valid_ident(fields.text("id", ""), 32)) {
        return OpResult{false, dom_status_error(Status::BadArg)};
    }
    string ident = fields.text("id", "");
    if (registry_.get(ident) == nullptr) {
        return OpResult{false, dom_status_error(Status::NotFound)};
    }
    journal_.record("REMOVE", registry_);
    registry_.remove(ident);
    return OpResult{true, "OK REMOVE id=" + ident};
}

OpResult OperationEngine::apply_rollback(const FieldMap &fields) {
    if (!lex_exact_fields(fields, {"n"})) {
        return OpResult{false, dom_status_error(Status::BadArg)};
    }
    i64 steps = 0;
    if (!lex_parse_bounded(fields.text("n", ""), 0, 1000000, steps)) {
        return OpResult{false, dom_status_error(Status::BadArg)};
    }
    int applied = journal_.rewind(registry_, steps);
    return OpResult{true, "OK ROLLBACK applied=" + to_string(applied) +
                              " history=" + to_string(journal_.depth())};
}
