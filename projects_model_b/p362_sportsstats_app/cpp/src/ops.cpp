#include "common.hpp"

using namespace std;
using namespace engine;

Engine::Engine(Registry &roster, Journal &log) : registry(roster), journal(log) {}

string Engine::register_player(const Fields &fields) {
    const Player player = parse_register(fields);
    if (registry.has(player.player_id)) {
        throw Error{Status::Duplicate, "id=" + player.player_id};
    }
    journal.capture(registry);
    registry.add(player);
    return "OK REGISTER id=" + player.player_id + " players=" + to_string(registry.count());
}

string Engine::record_match(const Fields &fields) {
    const RecordValues values = parse_record(fields);
    Player *player = registry.find(values.id);
    if (player == nullptr) {
        throw Error{Status::NotFound, "id=" + values.id};
    }
    journal.capture(registry);
    player->games += 1;
    player->points += values.points;
    player->assists += values.assists;
    player->minutes += values.minutes;
    if (values.result == "win") {
        player->wins += 1;
    } else if (values.result == "draw") {
        player->draws += 1;
    }
    return "OK RECORD id=" + player->player_id + " games=" + to_string(player->games) +
           " wins=" + to_string(player->wins) + " points=" + to_string(player->points) +
           " assists=" + to_string(player->assists) + " minutes=" + to_string(player->minutes);
}

string Engine::update_player(const Fields &fields) {
    const UpdateValues values = parse_update(fields);
    Player *player = registry.find(values.id);
    if (player == nullptr) {
        throw Error{Status::NotFound, "id=" + values.id};
    }
    journal.capture(registry);
    if (values.has_name) {
        player->name = values.name;
    }
    if (values.has_team) {
        player->team = values.team;
    }
    if (values.has_rating) {
        player->rating = values.rating;
    }
    return "OK UPDATE id=" + player->player_id + " name=" + player->name +
           " team=" + player->team + " rating=" + to_string(player->rating);
}

string Engine::remove_player(const Fields &fields) {
    require_fields(fields, {"id"});
    reject_unknown(fields, {"id"});
    const string id = ident(fields.at("id"), "id", 16);
    if (!registry.has(id)) {
        throw Error{Status::NotFound, "id=" + id};
    }
    journal.capture(registry);
    registry.erase(id);
    return "OK REMOVE id=" + id + " players=" + to_string(registry.count());
}

string Engine::rollback(const Fields &fields) {
    require_fields(fields, {"steps"});
    reject_unknown(fields, {"steps"});
    const i64 steps = parse_int(fields.at("steps"), 0, 1000, "steps");
    const size_t remaining = journal.rewind(registry, steps);
    return "OK ROLLBACK steps=" + to_string(steps) + " history=" + to_string(remaining);
}
