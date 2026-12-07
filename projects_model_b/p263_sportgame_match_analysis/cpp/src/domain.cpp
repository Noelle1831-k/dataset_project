#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

const i64 VERDICT_ELITE = 20000;
const i64 VERDICT_STRONG = 12000;
const i64 VERDICT_SOLID = 6000;

i64 limit_of(const string& field) {
    if (field == "goals") {
        return 99;
    }
    if (field == "assists") {
        return 99;
    }
    return 999;
}

}  // namespace

Match engine::build_match(const string& match_id, const string& sport,
                          const string& home, const string& away) {
    Match match;
    match.id = match_id;
    match.sport = sport;
    match.home = home;
    match.away = away;
    match.recorded = false;
    return match;
}

bool engine::is_recorded(const Match& match) {
    return match.recorded;
}

i64 engine::performance_score(const Match& match) {
    if (!match.recorded) {
        return 0;
    }
    return match.goals * 400 + match.assists * 250 + match.minutes * 5;
}

string engine::status_text(const Match& match) {
    return match.recorded ? "recorded" : "pending";
}

string engine::verdict_for(i64 score, bool recorded) {
    if (!recorded) {
        return "PENDING";
    }
    if (score >= VERDICT_ELITE) {
        return "ELITE";
    }
    if (score >= VERDICT_STRONG) {
        return "STRONG";
    }
    if (score >= VERDICT_SOLID) {
        return "SOLID";
    }
    return "DEVELOPING";
}

i64 engine::field_value(const Match& match, const string& field) {
    if (!match.recorded) {
        return -1;
    }
    if (field == "goals") {
        return match.goals;
    }
    if (field == "assists") {
        return match.assists;
    }
    return match.minutes;
}

bool engine::apply_metric(Match& match, const string& field, i64 value) {
    if (field == "goals") {
        match.goals = value;
    } else if (field == "assists") {
        match.assists = value;
    } else if (field == "minutes") {
        match.minutes = value;
    } else {
        return false;
    }
    match.recorded = true;
    return true;
}

const vector<string>& engine::metric_fields() {
    static const vector<string> fields = {"goals", "assists", "minutes"};
    return fields;
}

string engine::render_metric(const Match& match, const string& field) {
    if (!match.recorded) {
        return "-";
    }
    return std::to_string(field_value(match, field));
}

string engine::render_score(const Match& match) {
    if (!match.recorded) {
        return "-";
    }
    return std::to_string(performance_score(match));
}

i64 engine::metric_limit(const string& field) {
    return limit_of(field);
}
