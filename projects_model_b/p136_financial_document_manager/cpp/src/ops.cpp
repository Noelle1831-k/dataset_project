#include "common.hpp"

namespace engine {
using namespace std;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::reg(vector<string> args) {
    if (args.size() != 5) {
        return {"ERR SYNTAX"};
    }
    auto amount = lex_amount(args[2]);
    auto retention = lex_retention(args[3]);
    auto security = lex_security(args[4]);
    if (!lex_id(args[0]) || !lex_category(args[1])) {
        return {"ERR ARG"};
    }
    if (!amount || !retention || !security) {
        return {"ERR RANGE"};
    }
    if (registry_.contains(args[0])) {
        return {"ERR EXISTS"};
    }
    auto doc = dom_build(args[0], args[1], *amount, *retention, *security);
    if (!doc) {
        return {"ERR ARG"};
    }
    journal_.record(registry_);
    registry_.insert(*doc);
    return {"OK REGISTERED " + args[0] + " amount=" + to_string(*amount) +
            " retention=" + to_string(*retention) + " security=" + to_string(*security)};
}

vector<string> OperationEngine::update(vector<string> args) {
    if (args.size() != 4) {
        return {"ERR SYNTAX"};
    }
    auto amount = lex_amount(args[1]);
    auto retention = lex_retention(args[2]);
    auto security = lex_security(args[3]);
    if (!lex_id(args[0])) {
        return {"ERR ARG"};
    }
    if (!amount || !retention || !security) {
        return {"ERR RANGE"};
    }
    const Document *current = registry_.find(args[0]);
    if (current == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    auto revised = dom_revise(*current, *amount, *retention, *security);
    if (!revised) {
        return {"ERR ARG"};
    }
    journal_.record(registry_);
    registry_.replace(*revised);
    return {"OK UPDATED " + args[0] + " version=" + to_string(revised->version)};
}

vector<string> OperationEngine::remove(vector<string> args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    if (!lex_id(args[0])) {
        return {"ERR ARG"};
    }
    if (!registry_.contains(args[0])) {
        return {"ERR NOT_FOUND"};
    }
    journal_.record(registry_);
    registry_.erase(args[0]);
    return {"OK REMOVED " + args[0]};
}

vector<string> OperationEngine::rollback(vector<string> args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    auto steps = lex_steps(args[0]);
    if (!steps) {
        return {"ERR RANGE"};
    }
    if (journal_.depth() == 0) {
        return {"ERR EMPTY"};
    }
    i64 applied = journal_.rollback(registry_, *steps);
    return {"OK ROLLBACK applied=" + to_string(applied) +
            " documents=" + to_string(registry_.count())};
}
}
