#include "common.hpp"

using namespace std;

namespace engine {

Engine::Engine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

string Engine::describe(const Project &project) const {
    const Estimate estimate = dom_estimate(project);
    return "total=" + to_string(estimate.total) +
           " status=" + dom_status_for(estimate.total);
}

Status Engine::register_project(const vector<string> &tokens,
                                vector<string> &lines) {
    if (tokens.empty()) {
        return Status::BadSyntax;
    }
    string ident;
    Status status = lex_decode_id(tokens[0], ident);
    if (status != Status::Ok) {
        return status;
    }
    Fields fields;
    const vector<string> rest(tokens.begin() + 1, tokens.end());
    status = lex_decode_assignments(rest, fields);
    if (status != Status::Ok) {
        return status;
    }
    if (fields.values.empty()) {
        return Status::MissingField;
    }
    status = lex_validate_build(fields, true);
    if (status != Status::Ok) {
        return status;
    }
    Project project;
    status = dom_build(ident, fields, project);
    if (status != Status::Ok) {
        return status;
    }
    if (registry_.get(ident) != nullptr) {
        return Status::Exists;
    }
    journal_.record("REGISTER", ident, registry_.snapshot());
    registry_.add(project);
    lines.push_back("OK REGISTER id=" + ident + " " + describe(project));
    return Status::Ok;
}

Status Engine::update_project(const vector<string> &tokens,
                              vector<string> &lines) {
    if (tokens.empty()) {
        return Status::BadSyntax;
    }
    string ident;
    Status status = lex_decode_id(tokens[0], ident);
    if (status != Status::Ok) {
        return status;
    }
    Fields fields;
    const vector<string> rest(tokens.begin() + 1, tokens.end());
    status = lex_decode_assignments(rest, fields);
    if (status != Status::Ok) {
        return status;
    }
    if (fields.values.empty()) {
        return Status::MissingField;
    }
    status = lex_validate_build(fields, false);
    if (status != Status::Ok) {
        return status;
    }
    const Project *current = registry_.get(ident);
    if (current == nullptr) {
        return Status::NotFound;
    }
    Project changed = *current;
    status = dom_apply(changed, fields);
    if (status != Status::Ok) {
        return status;
    }
    journal_.record("UPDATE", ident, registry_.snapshot());
    registry_.put(changed);
    lines.push_back("OK UPDATE id=" + ident + " " + describe(changed));
    return Status::Ok;
}

Status Engine::remove_project(const vector<string> &tokens,
                              vector<string> &lines) {
    if (tokens.size() != 1) {
        return Status::BadSyntax;
    }
    string ident;
    Status status = lex_decode_id(tokens[0], ident);
    if (status != Status::Ok) {
        return status;
    }
    if (registry_.get(ident) == nullptr) {
        return Status::NotFound;
    }
    journal_.record("REMOVE", ident, registry_.snapshot());
    registry_.remove(ident);
    lines.push_back("OK REMOVE id=" + ident + " count=" + to_string(registry_.count()));
    return Status::Ok;
}

Status Engine::rollback(const vector<string> &tokens,
                        vector<string> &lines) {
    if (tokens.size() > 1) {
        return Status::BadSyntax;
    }
    i64 steps = 1;
    if (tokens.size() == 1) {
        Status status = lex_decode_uint(tokens[0], steps);
        if (status != Status::Ok) {
            return status;
        }
    }
    if (steps == 0) {
        return Status::BadArgument;
    }
    if (journal_.depth() == 0) {
        return Status::NoHistory;
    }
    Snapshot target;
    Status status = Status::Ok;
    if (!journal_.revert(static_cast<int>(steps), target, status)) {
        return status;
    }
    registry_.restore(target);
    lines.push_back("OK ROLLBACK reverted=" + to_string(steps) +
                    " count=" + to_string(registry_.count()));
    return Status::Ok;
}

Status Engine::filter(const vector<string> &tokens, vector<string> &lines) {
    Fields fields;
    Status status = lex_decode_assignments(tokens, fields);
    if (status != Status::Ok) {
        return status;
    }
    status = lex_validate_filter(fields);
    if (status != Status::Ok) {
        return status;
    }
    lines = srch_filter(registry_.all_projects(), fields);
    return Status::Ok;
}

Status Engine::leaderboard(const vector<string> &tokens,
                           vector<string> &lines) {
    if (tokens.size() > 1) {
        return Status::BadSyntax;
    }
    i64 limit = 5;
    if (tokens.size() == 1) {
        Status status = lex_decode_uint(tokens[0], limit);
        if (status != Status::Ok) {
            return status;
        }
        if (limit == 0 || limit > 1000) {
            return Status::BadValue;
        }
    }
    lines = srch_leaderboard(registry_.all_projects(), limit);
    return Status::Ok;
}

Status Engine::report(const vector<string> &tokens, vector<string> &lines) {
    if (!tokens.empty()) {
        return Status::BadSyntax;
    }
    lines = met_report_lines(registry_.all_projects());
    return Status::Ok;
}

}  // namespace engine
