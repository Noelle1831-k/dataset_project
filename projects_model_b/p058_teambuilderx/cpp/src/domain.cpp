#include "common.hpp"

using namespace std;

namespace engine {

i64 Athlete::train(i64 delta) {
    rating = min<i64>(99, rating + delta);
    sessions += 1;
    return rating;
}

bool build_athlete(const vector<string> &tokens, Athlete &athlete, string &error) {
    if (tokens.size() != 5) { error = "BAD_SYNTAX"; return false; }
    string ident;
    string sport;
    string role;
    if (!parse_word(tokens[0], 1, 12, ident, error)) return false;
    if (!require_sport(tokens[1], error)) return false;
    if (!require_role(tokens[2], error)) return false;
    sport = tokens[1];
    role = tokens[2];
    i64 rating = 0;
    i64 salary = 0;
    if (!parse_int(tokens[3], 1, 99, rating, error)) return false;
    if (!parse_int(tokens[4], 0, 50000, salary, error)) return false;
    athlete = Athlete{ident, sport, role, rating, salary, 0};
    return true;
}

}  // namespace engine
