#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::scale_bp(i64 funded, i64 target) {
    if (target <= 0) {
        return 0;
    }
    i64 bp = (funded * BP_SCALE) / target;
    if (bp > BP_SCALE) {
        return BP_SCALE;
    }
    if (bp < 0) {
        return 0;
    }
    return bp;
}

i64 engine::gap_of(i64 funded, i64 target) {
    i64 missing = target - funded;
    return missing > 0 ? missing : 0;
}

string engine::status_for(i64 bp) {
    if (bp >= BP_SCALE) {
        return "COMPLETE";
    }
    if (bp > 0) {
        return "ACTIVE";
    }
    return "IDLE";
}

i64 Goal::progress_bp() const {
    return scale_bp(funded_cents, target_cents);
}

i64 Goal::gap_cents() const {
    return gap_of(funded_cents, target_cents);
}

string Goal::status() const {
    return status_for(progress_bp());
}

void engine::validate_id(const string &value) {
    if (value.empty() || value.size() > MAX_ID_LEN) {
        throw ProtocolError(Code::Range);
    }
    if (value.find('=') != string::npos || value.find(',') != string::npos) {
        throw ProtocolError(Code::Syntax);
    }
}

void engine::validate_category(const string &value) {
    if (value.empty() || value.size() > MAX_CATEGORY_LEN) {
        throw ProtocolError(Code::Range);
    }
    if (value.find('=') != string::npos) {
        throw ProtocolError(Code::Syntax);
    }
}

void engine::validate_amount(i64 value, bool allow_zero) {
    if (value < 0 || (value == 0 && !allow_zero)) {
        throw ProtocolError(Code::Range);
    }
    if (value > MAX_AMOUNT) {
        throw ProtocolError(Code::Range);
    }
}

void engine::validate_target(i64 value) {
    if (value <= 0 || value > MAX_TARGET) {
        throw ProtocolError(Code::Range);
    }
}

void engine::validate_due(i64 value) {
    if (value < 0 || value > MAX_DUE_DAY) {
        throw ProtocolError(Code::Range);
    }
}

void engine::validate_status(const string &value) {
    if (value != "COMPLETE" && value != "ACTIVE" && value != "IDLE") {
        throw ProtocolError(Code::Range);
    }
}

Goal engine::build_goal(const string &goal_id, i64 target_cents, i64 due_day, i64 seq) {
    validate_id(goal_id);
    validate_target(target_cents);
    validate_due(due_day);
    Goal goal;
    goal.goal_id = goal_id;
    goal.target_cents = target_cents;
    goal.funded_cents = 0;
    goal.due_day = due_day;
    goal.seq = seq;
    return goal;
}
