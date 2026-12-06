#include "app.hpp"

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

int avg_tier_milli(State &state, const std::string &eid) {
    int total = 0;
    int count = 0;
    for (std::size_t i = 0; i < state.attendees.size(); ++i) {
        const Attendee &row = state.attendees[i];
        if (row.eid != eid) {
            continue;
        }
        total += state.players[row.pid].tier;
        ++count;
    }
    if (count == 0) {
        return 0;
    }
    return total * 1000 / count;
}

int score_game(const Event &event, const Game &game, int party, int avg_milli) {
    int fit = 100 - std::abs(2 * party - (game.minp + game.maxp));
    if (fit < 0) {
        fit = 0;
    }
    int target = (avg_milli * 2 + 500) / 1000;
    int cx = 50 - 5 * std::abs(game.complexity - target);
    if (cx < 0) {
        cx = 0;
    }
    int dur = (event.minutes - game.minutes) * 100 / event.minutes;
    return fit * 3 + cx * 2 + dur;
}

Outcome cmd_recommend(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2 && tokens.size() != 3) {
        return make_err("BAD_ARGS");
    }
    const std::string &eid = tokens[1];
    int k = 3;
    if (tokens.size() == 3) {
        bool k_ok = false;
        k = parse_int(tokens[2], 1, MAX_K, k_ok);
        if (!k_ok) {
            return make_err("BAD_ARGS");
        }
    }
    Event *event = find_event(state, eid);
    if (event == 0) {
        return make_err("NO_EVENT");
    }
    int party = party_size(state, eid);
    if (party == 0) {
        return make_err("NO_ATTENDEES");
    }
    int avg_milli = avg_tier_milli(state, eid);
    std::vector<Game *> pool;
    for (std::map<std::string, Game>::iterator it = state.games.begin();
         it != state.games.end(); ++it) {
        Game &game = it->second;
        if (party < game.minp || party > game.maxp) {
            continue;
        }
        if (game.minutes > event->minutes) {
            continue;
        }
        pool.push_back(&game);
    }
    std::sort(pool.begin(), pool.end(), [event, party, avg_milli](Game *left, Game *right) {
        int ls = score_game(*event, *left, party, avg_milli);
        int rs = score_game(*event, *right, party, avg_milli);
        if (ls != rs) {
            return ls > rs;
        }
        if (left->minutes != right->minutes) {
            return left->minutes < right->minutes;
        }
        return left->id < right->id;
    });
    if (static_cast<int>(pool.size()) > k) {
        pool.resize(static_cast<std::size_t>(k));
    }
    std::vector<std::string> lines;
    lines.push_back("REC " + eid + " n=" + std::to_string(pool.size()) +
                    " party=" + std::to_string(party));
    for (std::size_t i = 0; i < pool.size(); ++i) {
        Game &game = *pool[i];
        lines.push_back("G " + game.id + " " +
                        std::to_string(score_game(*event, game, party, avg_milli)) + " " +
                        std::to_string(game.minutes) + " " + game.title);
    }
    return make_ok(lines);
}
