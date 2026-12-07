#include "common.hpp"

using namespace std;
using namespace engine;

const vector<string> engine::SPORTS{"basketball", "football", "tennis", "running"};
const vector<string> engine::RESULTS{"win", "loss", "draw"};
const vector<string> engine::METRICS{"impact", "points", "assists", "minutes", "efficiency"};

Player::Player()
    : rating(0), games(0), wins(0), draws(0), points(0), assists(0), minutes(0) {}

Player::Player(const string &id, const string &player_name, const string &sport_name,
               const string &team_name, i64 value)
    : player_id(id), name(player_name), sport(sport_name), team(team_name),
      rating(value), games(0), wins(0), draws(0), points(0), assists(0), minutes(0) {}

i64 Player::impact() const {
    return points * 2 + assists * 3 + wins * 5 + rating;
}

i64 Player::efficiency() const {
    if (minutes <= 0) {
        return 0;
    }
    return (points + 2 * assists + 3 * wins) * 100 / minutes;
}

i64 Player::metric(const string &metric_name) const {
    if (metric_name == "impact") {
        return impact();
    }
    if (metric_name == "efficiency") {
        return efficiency();
    }
    if (metric_name == "points") {
        return points;
    }
    if (metric_name == "assists") {
        return assists;
    }
    return minutes;
}

string engine::parse_sport(const Fields &fields) {
    const string sport = fields.at("sport");
    if (find(SPORTS.begin(), SPORTS.end(), sport) == SPORTS.end()) {
        throw Error{Status::BadArg, "sport=" + sport};
    }
    return sport;
}

Player engine::parse_register(const Fields &fields) {
    require_fields(fields, {"id", "name", "sport", "team", "rating"});
    reject_unknown(fields, {"id", "name", "sport", "team", "rating"});
    const string id = ident(fields.at("id"), "id", 16);
    const string name = ident(fields.at("name"), "name", 24);
    const string team = ident(fields.at("team"), "team", 24);
    const i64 rating = parse_int(fields.at("rating"), 1, 100, "rating");
    return Player(id, name, parse_sport(fields), team, rating);
}

RecordValues engine::parse_record(const Fields &fields) {
    require_fields(fields, {"id", "points", "assists", "minutes", "result"});
    reject_unknown(fields, {"id", "points", "assists", "minutes", "result"});
    const string result = fields.at("result");
    if (find(RESULTS.begin(), RESULTS.end(), result) == RESULTS.end()) {
        throw Error{Status::BadArg, "result=" + result};
    }
    RecordValues values;
    values.id = ident(fields.at("id"), "id", 16);
    values.points = parse_int(fields.at("points"), 0, 200, "points");
    values.assists = parse_int(fields.at("assists"), 0, 100, "assists");
    values.minutes = parse_int(fields.at("minutes"), 1, 120, "minutes");
    values.result = result;
    return values;
}

UpdateValues engine::parse_update(const Fields &fields) {
    require_fields(fields, {"id"});
    reject_unknown(fields, {"id", "name", "team", "rating"});
    UpdateValues values;
    if (fields.count("name") != 0) {
        values.has_name = true;
        values.name = ident(fields.at("name"), "name", 24);
    }
    if (fields.count("team") != 0) {
        values.has_team = true;
        values.team = ident(fields.at("team"), "team", 24);
    }
    if (fields.count("rating") != 0) {
        values.has_rating = true;
        values.rating = parse_int(fields.at("rating"), 1, 100, "rating");
    }
    if (!values.has_name && !values.has_team && !values.has_rating) {
        throw Error{Status::BadArg, "missing=field"};
    }
    values.id = ident(fields.at("id"), "id", 16);
    return values;
}
