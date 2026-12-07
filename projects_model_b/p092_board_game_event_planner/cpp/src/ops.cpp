#include "common.hpp"

#include <algorithm>
#include <map>
#include <string>
#include <vector>

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Repository &repository, JournalLog &journal)
    : repository_(repository), journal_(journal) {}

vector<string> OperationEngine::createEvent(const map<string, string> &fields) {
    lexRequireFields(fields, {"id", "name", "day", "duration", "capacity"});
    Event event = domMakeEvent(fields);
    repository_.addEvent(event);
    return {"EVENT " + event.id + " day=" + to_string(event.day) +
            " duration=" + to_string(event.duration) +
            " capacity=" + to_string(event.capacity)};
}

vector<string> OperationEngine::createGame(const map<string, string> &fields) {
    lexRequireFields(fields,
                     {"id", "name", "min", "max", "minutes", "complexity"});
    Game game = domMakeGame(fields);
    repository_.addGame(game);
    return {"GAME " + game.id + " players=" + to_string(game.minPlayers) + "-" +
            to_string(game.maxPlayers) + " minutes=" +
            to_string(game.minutes) + " complexity=" +
            to_string(game.complexity)};
}

vector<string> OperationEngine::join(const map<string, string> &fields) {
    lexRequireFields(fields, {"event", "player"});
    Event &event = repository_.event(lexWord(fields.at("event")));
    const string player = lexWord(fields.at("player"));
    domAddAttendee(event, player);
    return {"JOIN " + event.id + " " + player +
            " attendees=" + to_string(event.attendees.size())};
}

vector<string> OperationEngine::plan(const map<string, string> &fields) {
    lexRequireFields(fields, {"event", "game"});
    Event &event = repository_.event(lexWord(fields.at("event")));
    Game &game = repository_.game(lexWord(fields.at("game")));
    const i64 players = domValidatePlan(event, game);
    const i64 seq = repository_.nextSequence();
    Plan plan{seq, game.id, players, game.minutes, game.complexity};
    event.plans.push_back(plan);
    journal_.recordPlan(event.id, plan);
    return {"PLAN " + event.id + " seq=" + to_string(seq) + " game=" + game.id +
            " players=" + to_string(players) +
            " minutes=" + to_string(game.minutes)};
}

vector<string> OperationEngine::cancel(const map<string, string> &fields) {
    lexRequireFields(fields, {"event"}, {"player", "seq"});
    Event &event = repository_.event(lexWord(fields.at("event")));
    const bool hasPlayer = fields.count("player") != 0;
    const bool hasSeq = fields.count("seq") != 0;
    if (hasPlayer == hasSeq) {
        throw ProtocolFault(Status::BadArg);
    }
    if (hasPlayer) {
        const string player = lexWord(fields.at("player"));
        domRemoveAttendee(event, player);
        return {"CANCEL " + event.id + " player=" + player +
                " attendees=" + to_string(event.attendees.size())};
    }
    const i64 seq = lexInt(fields.at("seq"), 1, 1000000000);
    auto found = event.plans.end();
    for (auto item = event.plans.begin(); item != event.plans.end(); ++item) {
        if (item->seq == seq) {
            found = item;
            break;
        }
    }
    if (found == event.plans.end()) {
        throw ProtocolFault(Status::NotFound);
    }
    event.plans.erase(found);
    journal_.dropPlan(event.id, seq);
    return {"CANCEL " + event.id + " plan=" + to_string(seq) +
            " plans=" + to_string(event.plans.size())};
}

vector<string> OperationEngine::undo(const map<string, string> &fields) {
    lexRequireFields(fields, {"event"});
    Event &event = repository_.event(lexWord(fields.at("event")));
    Plan plan{};
    if (!journal_.undoPlan(event.id, plan)) {
        throw ProtocolFault(Status::NoPlan);
    }
    auto kept = remove_if(event.plans.begin(), event.plans.end(),
                          [plan](const Plan &item) {
                              return item.seq == plan.seq;
                          });
    event.plans.erase(kept, event.plans.end());
    return {"UNDO " + event.id + " seq=" + to_string(plan.seq)};
}
