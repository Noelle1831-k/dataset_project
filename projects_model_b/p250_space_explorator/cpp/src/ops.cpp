#include "common.hpp"

namespace engine {

Registry &OperationEngine::registry() {
    return registry_;
}

const Registry &OperationEngine::registry() const {
    return registry_;
}

std::vector<std::string> OperationEngine::handle(const std::string &cmd,
                                                 const std::vector<std::string> &args) {
    if (cmd == "REGISTER") {
        return do_register(args);
    }
    if (cmd == "UPDATE") {
        return do_update(args);
    }
    if (cmd == "REMOVE") {
        return do_remove(args);
    }
    if (cmd == "PROBE") {
        return do_probe(args);
    }
    if (cmd == "QUIZ") {
        return do_quiz(args);
    }
    if (cmd == "ROLLBACK") {
        return do_rollback(args);
    }
    if (cmd == "REPORT") {
        return do_report(args);
    }
    if (cmd == "INSPECT") {
        return do_inspect(args);
    }
    return std::vector<std::string>{"ERR UNKNOWN_CMD"};
}

std::vector<std::string> OperationEngine::do_register(const std::vector<std::string> &args) {
    Body body;
    std::string err;
    if (!build_body(args, body, err)) {
        return std::vector<std::string>{err};
    }
    if (!registry_.add(body)) {
        return std::vector<std::string>{"ERR DUP_ID"};
    }
    journal_.record("ADD", body.id, nullptr, &body);
    return std::vector<std::string>{"OK REGISTERED " + body.id + " " +
                                    std::to_string(registry_.count())};
}

std::vector<std::string> OperationEngine::do_update(const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    std::string id;
    std::string err;
    if (!lex_id(args[0], id, err)) {
        return std::vector<std::string>{err};
    }
    const Body *current = registry_.get(id);
    if (current == nullptr) {
        return std::vector<std::string>{"ERR NOT_FOUND"};
    }
    if (!decode_field(args[1], err)) {
        return std::vector<std::string>{err};
    }
    Body before = *current;
    Body updated = before;
    std::string text_value;
    i64 number_value = 0;
    bool is_text = false;
    if (!decode_field_value(args[1], args[2], text_value, number_value, is_text, err)) {
        return std::vector<std::string>{err};
    }
    if (is_text) {
        if (args[1] == "name") {
            updated.name = text_value;
        } else {
            updated.kind = text_value;
        }
    } else if (args[1] == "orbit") {
        updated.orbit = number_value;
    } else if (args[1] == "mass") {
        updated.mass = number_value;
    } else {
        updated.hazard = number_value;
    }
    registry_.replace(updated);
    journal_.record("MODIFY", id, &before, &updated);
    std::string rendered = is_text ? text_value : std::to_string(number_value);
    return std::vector<std::string>{"OK UPDATED " + id + " " + args[1] + "=" + rendered};
}

std::vector<std::string> OperationEngine::do_remove(const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    std::string id;
    std::string err;
    if (!lex_id(args[0], id, err)) {
        return std::vector<std::string>{err};
    }
    Body removed;
    if (!registry_.remove(id, removed)) {
        return std::vector<std::string>{"ERR NOT_FOUND"};
    }
    journal_.record("DELETE", id, &removed, nullptr);
    return std::vector<std::string>{"OK REMOVED " + id + " " +
                                    std::to_string(registry_.count())};
}

std::vector<std::string> OperationEngine::do_probe(const std::vector<std::string> &args) {
    if (args.empty()) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    if (args.size() > 4) {
        return std::vector<std::string>{"ERR BAD_ARG"};
    }
    std::vector<std::string> lines;
    for (std::size_t i = 0; i < args.size(); ++i) {
        std::string id;
        std::string err;
        if (!lex_id(args[i], id, err)) {
            lines.push_back("ERR BAD_ID");
            continue;
        }
        const Body *body = registry_.get(id);
        if (body == nullptr) {
            lines.push_back("ERR NOT_FOUND " + id);
        } else {
            lines.push_back(body->line());
        }
    }
    return lines;
}

std::vector<std::string> OperationEngine::do_quiz(const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    std::string id;
    std::string err;
    i64 hits = 0;
    i64 total = 0;
    if (!lex_id(args[0], id, err)) {
        return std::vector<std::string>{err};
    }
    if (!lex_int(args[1], 0, 1000, hits, err) || !lex_int(args[2], 1, 1000, total, err)) {
        return std::vector<std::string>{err};
    }
    if (hits > total) {
        return std::vector<std::string>{"ERR BAD_ARG"};
    }
    if (registry_.get(id) == nullptr) {
        return std::vector<std::string>{"ERR NOT_FOUND"};
    }
    i64 bp = (hits * 10000 + total / 2) / total;
    return std::vector<std::string>{"QUIZ " + id + " " + std::to_string(bp) + " " +
                                    grade_for(bp)};
}

std::vector<std::string> OperationEngine::do_rollback(const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    std::string err;
    i64 steps = 0;
    if (!lex_int(args[0], 1, 100, steps, err)) {
        return std::vector<std::string>{err};
    }
    i64 remaining = 0;
    if (!journal_.rollback(registry_, steps, remaining)) {
        return std::vector<std::string>{"ERR EMPTY"};
    }
    return std::vector<std::string>{"OK ROLLBACK " + std::to_string(remaining) + " " +
                                    std::to_string(registry_.count())};
}

std::vector<std::string> OperationEngine::do_report(const std::vector<std::string> &args) {
    if (!args.empty()) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    return std::vector<std::string>{render_report(registry_)};
}

std::vector<std::string> OperationEngine::do_inspect(const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return std::vector<std::string>{"ERR SYNTAX"};
    }
    std::string id;
    std::string err;
    if (!lex_id(args[0], id, err)) {
        return std::vector<std::string>{err};
    }
    const Body *body = registry_.get(id);
    if (body == nullptr) {
        return std::vector<std::string>{"ERR NOT_FOUND"};
    }
    return std::vector<std::string>{body->line(),
                                    "HIST " + std::to_string(journal_.revisions_for(id)),
                                    "SCORE " + std::to_string(body->score())};
}

}  // namespace engine
