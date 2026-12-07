#include "common.hpp"

namespace engine {

using namespace std;

namespace {

const char *NOT_INIT = "ERR STATE not_init";

}  // namespace

string ops_room(Repository &repo, Journal &journal, const Args &args) {
    if (!repo.initialized) {
        return NOT_INIT;
    }
    if (repo.isFull()) {
        return "ERR ROOM_LIMIT";
    }
    const string rid = args.get("id");
    if (repo.find(rid) != nullptr) {
        return "ERR DUP id=" + rid;
    }
    const i64 tier = args.number("tier", TIER_MIN);
    const i64 reward = args.number("reward", REWARD_MIN);
    const i64 cost = args.number("cost", COST_MIN);
    Room room;
    if (!dom_make_room(rid, tier, reward, cost, room)) {
        return "ERR ARG room";
    }
    journal.record(repo.snapshot());
    repo.add(room);
    return "OK ROOM id=" + rid + " tier=" + to_string(tier) + " reward=" +
           to_string(reward) + " cost=" + to_string(cost);
}

string ops_enter(Repository &repo, Journal &journal, const Args &args) {
    if (!repo.initialized) {
        return NOT_INIT;
    }
    const string rid = args.get("room");
    Room *room = repo.find(rid);
    if (room == nullptr) {
        return "ERR NO_ROOM id=" + rid;
    }
    if (room->state != STATE_LOCKED) {
        return "ERR ROOM_STATE id=" + rid + " state=" + room->state;
    }
    if (repo.focus < room->cost) {
        return "ERR FOCUS need=" + to_string(room->cost) + " have=" + to_string(repo.focus);
    }
    journal.record(repo.snapshot());
    repo.focus -= room->cost;
    room->state = STATE_OPEN;
    repo.turns += 1;
    return "OK ENTER id=" + rid + " focus=" + to_string(repo.focus);
}

string ops_hint(Repository &repo, Journal &journal, const Args &args) {
    if (!repo.initialized) {
        return NOT_INIT;
    }
    const string rid = args.get("room");
    Room *room = repo.find(rid);
    if (room == nullptr) {
        return "ERR NO_ROOM id=" + rid;
    }
    if (room->state != STATE_OPEN) {
        return "ERR ROOM_STATE id=" + rid + " state=" + room->state;
    }
    if (room->hints >= HINT_MAX) {
        return "ERR HINT_LIMIT id=" + rid;
    }
    if (repo.focus < HINT_COST) {
        return "ERR FOCUS need=" + to_string(HINT_COST) + " have=" + to_string(repo.focus);
    }
    journal.record(repo.snapshot());
    room->hints += 1;
    repo.focus -= HINT_COST;
    repo.turns += 1;
    return "OK HINT id=" + rid + " hints=" + to_string(room->hints) +
           " focus=" + to_string(repo.focus);
}

string ops_solve(Repository &repo, Journal &journal, const Args &args) {
    if (!repo.initialized) {
        return NOT_INIT;
    }
    const string rid = args.get("room");
    Room *room = repo.find(rid);
    if (room == nullptr) {
        return "ERR NO_ROOM id=" + rid;
    }
    if (room->state != STATE_OPEN) {
        return "ERR ROOM_STATE id=" + rid + " state=" + room->state;
    }
    const i64 payout = dom_payout(room->reward, room->hints);
    journal.record(repo.snapshot());
    room->payout = payout;
    room->state = STATE_SOLVED;
    repo.score += payout;
    repo.focus = dom_clamp(repo.focus + 2, 0, repo.focusCap);
    repo.hp = dom_clamp(repo.hp + room->tier * 2, 0, repo.maxhp);
    repo.turns += 1;
    i64 solved = 0;
    i64 openRooms = 0;
    i64 locked = 0;
    repo.counts(solved, openRooms, locked);
    return "OK SOLVE id=" + rid + " payout=" + to_string(payout) + " score=" +
           to_string(repo.score) + " solved=" + to_string(solved);
}

}  // namespace engine
