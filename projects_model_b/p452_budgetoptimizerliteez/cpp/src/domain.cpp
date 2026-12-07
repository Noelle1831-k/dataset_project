#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::dom_usage_bp(const Budget &budget) {
    return (budget.spent * 10000LL) / budget.limit;
}

BudgetState engine::dom_state_for(i64 bp) {
    if (bp < kUnderCeil) {
        return BudgetState::Under;
    }
    if (bp <= kNearCeil) {
        return BudgetState::Near;
    }
    return BudgetState::Over;
}

string engine::dom_state_name(BudgetState state) {
    if (state == BudgetState::Under) {
        return "UNDER";
    }
    if (state == BudgetState::Near) {
        return "NEAR";
    }
    return "OVER";
}

bool engine::dom_parse_state(string text, BudgetState &state) {
    if (text == "UNDER") {
        state = BudgetState::Under;
        return true;
    }
    if (text == "NEAR") {
        state = BudgetState::Near;
        return true;
    }
    if (text == "OVER") {
        state = BudgetState::Over;
        return true;
    }
    return false;
}

string engine::dom_format_row(const Budget &budget) {
    i64 bp = dom_usage_bp(budget);
    string state = dom_state_name(dom_state_for(bp));
    return "ROW id=" + budget.id + " cat=" + budget.category +
           " limit=" + to_string(budget.limit) + " spent=" + to_string(budget.spent) +
           " usage_bp=" + to_string(bp) + " status=" + state;
}

string engine::status_code(Status code) {
    switch (code) {
        case Status::BadArg: return "ARG";
        case Status::NotFound: return "NOT_FOUND";
        case Status::Empty: return "EMPTY";
        case Status::Range: return "RANGE";
        case Status::Exists: return "EXISTS";
        case Status::Syntax: return "SYNTAX";
        default: return "ARG";
    }
}

Reply engine::error_reply(Status code) {
    return Reply{false, {"ERR " + status_code(code)}};
}
