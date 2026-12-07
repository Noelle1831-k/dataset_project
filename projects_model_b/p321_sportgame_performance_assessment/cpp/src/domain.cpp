#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::validToken(const string &text, size_t limit) {
    if (text.empty() || text.size() > limit) {
        return false;
    }
    for (char character : text) {
        bool letter = character >= 'a' && character <= 'z';
        bool upper = character >= 'A' && character <= 'Z';
        bool digit = character >= '0' && character <= '9';
        if (!letter && !upper && !digit && character != '_' && character != '-') {
            return false;
        }
    }
    return true;
}

bool engine::validSport(const string &sport) {
    return sport == "soccer" || sport == "basketball" || sport == "hockey" ||
           sport == "tennis" || sport == "rugby";
}

bool engine::fieldInRange(const string &field, i64 value) {
    if (field == "goals") {
        return value >= 0 && value <= 20;
    }
    if (field == "assists") {
        return value >= 0 && value <= 20;
    }
    if (field == "minutes") {
        return value >= 0 && value <= 120;
    }
    if (field == "rating") {
        return value >= 0 && value <= 100;
    }
    return false;
}

i64 engine::impact(const Record &record) {
    return record.goals * 100 + record.assists * 60 + record.minutes + record.rating * 10;
}

i64 engine::recordMetric(const Record &record, const string &metric) {
    if (metric == "goals") {
        return record.goals;
    }
    if (metric == "assists") {
        return record.assists;
    }
    if (metric == "minutes") {
        return record.minutes;
    }
    if (metric == "rating") {
        return record.rating;
    }
    if (metric == "rec") {
        return record.rec;
    }
    return impact(record);
}

bool engine::makeAthlete(const string &athlete, const string &sport,
                         const string &position, Athlete &out) {
    if (!validToken(athlete) || !validToken(position) || !validSport(sport)) {
        return false;
    }
    out.athlete = athlete;
    out.sport = sport;
    out.position = position;
    return true;
}

bool engine::makeRecord(i64 rec, const string &athlete, const string &match,
                        i64 goals, i64 assists, i64 minutes, i64 rating, Record &out) {
    if (!validToken(match) || !fieldInRange("goals", goals) ||
        !fieldInRange("assists", assists) || !fieldInRange("minutes", minutes) ||
        !fieldInRange("rating", rating)) {
        return false;
    }
    out.rec = rec;
    out.athlete = athlete;
    out.match = match;
    out.goals = goals;
    out.assists = assists;
    out.minutes = minutes;
    out.rating = rating;
    return true;
}
