#include "common.hpp"

#include <string>
#include <unordered_map>

using namespace std;
using namespace engine;

void Repository::addEvent(const Event &event) {
    if (events_.count(event.id) != 0) {
        throw ProtocolFault(Status::Duplicate);
    }
    events_[event.id] = event;
}

void Repository::addGame(const Game &game) {
    if (games_.count(game.id) != 0) {
        throw ProtocolFault(Status::Duplicate);
    }
    games_[game.id] = game;
}

Event &Repository::event(const string &eventId) {
    auto found = events_.find(eventId);
    if (found == events_.end()) {
        throw ProtocolFault(Status::NotFound);
    }
    return found->second;
}

Game &Repository::game(const string &gameId) {
    auto found = games_.find(gameId);
    if (found == games_.end()) {
        throw ProtocolFault(Status::NotFound);
    }
    return found->second;
}

i64 Repository::nextSequence() {
    sequence_ += 1;
    return sequence_;
}

const unordered_map<string, Game> &Repository::games() const {
    return games_;
}
