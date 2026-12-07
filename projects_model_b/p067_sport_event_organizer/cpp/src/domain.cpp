#include "common.hpp"

namespace engine {

const std::vector<std::string> &sport_codes() {
    static const std::vector<std::string> codes = {
        SPORT_SOCCER, SPORT_HOOPS, SPORT_TENNIS, SPORT_RELAY,
    };
    return codes;
}

const std::vector<std::string> &status_codes() {
    static const std::vector<std::string> codes = {
        STATUS_OPEN, STATUS_FULL, STATUS_LIVE,
    };
    return codes;
}

const char *status_code(Status status) {
    switch (status) {
        case Status::Ok:
            return "";
        case Status::BadArg:
            return "ARG";
        case Status::NotFound:
            return "NOTFOUND";
        case Status::Dup:
            return "DUP";
        case Status::Limit:
            return "LIMIT";
        case Status::State:
            return "STATE";
    }
    return "ARG";
}

std::string event_status(i64 teams_count, i64 capacity, i64 final_count) {
    if (final_count > 0) {
        return STATUS_LIVE;
    }
    if (teams_count >= capacity) {
        return STATUS_FULL;
    }
    return STATUS_OPEN;
}

std::string score_result(i64 home_score, i64 away_score) {
    if (home_score > away_score) {
        return RESULT_HOME;
    }
    if (home_score == away_score) {
        return RESULT_DRAW;
    }
    return RESULT_AWAY;
}

}  // namespace engine
