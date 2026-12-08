#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct Parsed {
    bool ok = false;
    bool role_given = false;
    string error;
    string ident;
    string hex_code;
    string role;
};

Parsed parse_define(const vector<string> &args) {
    Parsed parsed;
    if (args.size() != 3) {
        parsed.error = "ERR ARITY";
        return parsed;
    }
    if (!lex_decode_id(args[0], parsed.ident)) {
        parsed.error = "ERR BAD_ID";
        return parsed;
    }
    if (!lex_decode_hex(args[1], parsed.hex_code)) {
        parsed.error = "ERR BAD_HEX";
        return parsed;
    }
    if (!lex_decode_role(args[2], parsed.role)) {
        parsed.error = "ERR BAD_ROLE";
        return parsed;
    }
    parsed.ok = true;
    parsed.role_given = true;
    return parsed;
}

Parsed parse_update(const vector<string> &args) {
    Parsed parsed;
    if (args.size() != 2 && args.size() != 3) {
        parsed.error = "ERR ARITY";
        return parsed;
    }
    if (!lex_decode_id(args[0], parsed.ident)) {
        parsed.error = "ERR BAD_ID";
        return parsed;
    }
    if (!lex_decode_hex(args[1], parsed.hex_code)) {
        parsed.error = "ERR BAD_HEX";
        return parsed;
    }
    if (args.size() == 3) {
        if (!lex_decode_role(args[2], parsed.role)) {
            parsed.error = "ERR BAD_ROLE";
            return parsed;
        }
        parsed.role_given = true;
    }
    parsed.ok = true;
    return parsed;
}
}  // namespace

OperationEngine::OperationEngine(Repository &repo, JournalLog &journal)
    : repo_(repo), journal_(journal) {}

vector<string> OperationEngine::define(const vector<string> &args) {
    Parsed parsed = parse_define(args);
    if (!parsed.ok) {
        return {parsed.error};
    }
    if (repo_.has(parsed.ident)) {
        return {"ERR DUP_ID"};
    }
    journal_.record("DEFINE", repo_.snapshot());
    repo_.add(dom_build(parsed.ident, parsed.hex_code, parsed.role));
    return {"OK DEFINED " + parsed.ident};
}

vector<string> OperationEngine::update(const vector<string> &args) {
    Parsed parsed = parse_update(args);
    if (!parsed.ok) {
        return {parsed.error};
    }
    if (!repo_.has(parsed.ident)) {
        return {"ERR NOT_FOUND"};
    }
    if (!parsed.role_given) {
        parsed.role = repo_.get(parsed.ident).role;
    }
    journal_.record("UPDATE", repo_.snapshot());
    repo_.replace(dom_build(parsed.ident, parsed.hex_code, parsed.role));
    return {"OK UPDATED " + parsed.ident};
}

vector<string> OperationEngine::remove(const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARITY"};
    }
    string ident;
    if (!lex_decode_id(args[0], ident)) {
        return {"ERR BAD_ID"};
    }
    if (!repo_.has(ident)) {
        return {"ERR NOT_FOUND"};
    }
    journal_.record("REMOVE", repo_.snapshot());
    repo_.remove(ident);
    return {"OK REMOVED " + ident};
}

vector<string> OperationEngine::rollback(const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARITY"};
    }
    i64 steps = 0;
    if (!lex_decode_int(args[0], 1, 1000000, steps)) {
        return {"ERR BAD_ARG"};
    }
    if (journal_.available() == 0) {
        return {"ERR EMPTY"};
    }
    const int actual = journal_.rewind(static_cast<int>(steps), repo_);
    return {"OK ROLLBACK " + std::to_string(actual)};
}
