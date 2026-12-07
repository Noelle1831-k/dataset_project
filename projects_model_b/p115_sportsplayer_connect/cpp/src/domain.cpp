#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::decode_athlete(const vector<string>& tokens, Athlete& athlete,
                            string& error) {
    if (tokens.size() != 5) {
        error = "SYNTAX";
        return false;
    }
    i64 aid = 0;
    i64 skill = 0;
    i64 avail = 0;
    if (!parse_int(tokens[0], 1, 9999, aid) ||
        !parse_int(tokens[3], 1, 10, skill) ||
        !parse_int(tokens[4], 1, 40, avail)) {
        error = "ARG";
        return false;
    }
    if (!is_name(tokens[1]) || !is_sport(tokens[2])) {
        error = "ARG";
        return false;
    }
    athlete = Athlete{aid, tokens[1], tokens[2], skill, avail, 0, "ACTIVE"};
    return true;
}

bool engine::apply_field(Athlete& athlete, const string& field,
                         const string& raw, string& error) {
    if (field == "name") {
        if (!is_name(raw)) {
            error = "ARG";
            return false;
        }
        athlete.name = raw;
        return true;
    }
    if (field == "sport") {
        if (!is_sport(raw)) {
            error = "ARG";
            return false;
        }
        athlete.sport = raw;
        return true;
    }
    if (field == "skill") {
        i64 value = 0;
        if (!parse_int(raw, 1, 10, value)) {
            error = "ARG";
            return false;
        }
        athlete.skill = value;
        return true;
    }
    if (field == "avail") {
        i64 value = 0;
        if (!parse_int(raw, 1, 40, value)) {
            error = "ARG";
            return false;
        }
        athlete.avail = value;
        return true;
    }
    error = "FIELD";
    return false;
}

bool engine::can_match(const Athlete& left, const Athlete& right) {
    return left.id != right.id && left.sport == right.sport &&
        left.status == "ACTIVE" && right.status == "ACTIVE";
}

string engine::athlete_line(const Athlete& athlete) {
    ostringstream out;
    out << "ATHLETE " << athlete.id << ' ' << athlete.name << ' '
        << athlete.sport << ' ' << athlete.skill << ' ' << athlete.avail
        << ' ' << athlete.matches;
    return out.str();
}
