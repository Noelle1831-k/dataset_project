#include "common.hpp"

#include <algorithm>
#include <map>
#include <string>

using namespace std;
using namespace engine;

Event engine::domMakeEvent(const map<string, string> &fields) {
    Event event;
    event.id = lexWord(fields.at("id"));
    event.name = lexWord(fields.at("name"));
    event.day = lexInt(fields.at("day"), 1, 365);
    event.duration = lexInt(fields.at("duration"), 1, 720);
    event.capacity = lexInt(fields.at("capacity"), 1, 64);
    return event;
}

Game engine::domMakeGame(const map<string, string> &fields) {
    Game game;
    game.id = lexWord(fields.at("id"));
    game.name = lexWord(fields.at("name"));
    game.minPlayers = lexInt(fields.at("min"), 1, 32);
    game.maxPlayers = lexInt(fields.at("max"), 1, 32);
    if (game.maxPlayers < game.minPlayers) {
        throw ProtocolFault(Status::BadArg);
    }
    game.minutes = lexInt(fields.at("minutes"), 1, 600);
    game.complexity = lexInt(fields.at("complexity"), 1, 5);
    return game;
}

void engine::domAddAttendee(Event &event, const string &player) {
    if (static_cast<i64>(event.attendees.size()) >= event.capacity) {
        throw ProtocolFault(Status::Capacity);
    }
    if (find(event.attendees.begin(), event.attendees.end(), player) !=
        event.attendees.end()) {
        throw ProtocolFault(Status::DuplicatePlayer);
    }
    event.attendees.push_back(player);
}

void engine::domRemoveAttendee(Event &event, const string &player) {
    auto found = find(event.attendees.begin(), event.attendees.end(), player);
    if (found == event.attendees.end()) {
        throw ProtocolFault(Status::MissingAttendee);
    }
    event.attendees.erase(found);
}

i64 engine::domValidatePlan(const Event &event, const Game &game) {
    if (event.attendees.empty()) {
        throw ProtocolFault(Status::PlayerRange);
    }
    const i64 players = static_cast<i64>(event.attendees.size());
    if (players < game.minPlayers || players > game.maxPlayers) {
        throw ProtocolFault(Status::PlayerRange);
    }
    if (game.minutes > event.duration) {
        throw ProtocolFault(Status::Duration);
    }
    for (const Plan &plan : event.plans) {
        if (plan.gameId == game.id) {
            throw ProtocolFault(Status::GamePlanned);
        }
    }
    return players;
}
