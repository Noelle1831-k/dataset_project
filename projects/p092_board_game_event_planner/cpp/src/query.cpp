#include "app.hpp"

#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace {

bool roster_less(State *state, const Attendee *left, const Attendee *right) {
    int lt = state->players[left->pid].tier;
    int rt = state->players[right->pid].tier;
    if (lt != rt) {
        return lt > rt;
    }
    return left->pid < right->pid;
}

}  // namespace

Outcome cmd_query(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 2)) {
        return make_err("BAD_ARGS");
    }
    const std::string &eid = tokens[1];
    if (find_event(state, eid) == 0) {
        return make_err("NO_EVENT");
    }
    std::vector<Attendee *> rows;
    for (std::size_t i = 0; i < state.attendees.size(); ++i) {
        if (state.attendees[i].eid == eid) {
            rows.push_back(&state.attendees[i]);
        }
    }
    std::sort(rows.begin(), rows.end(),
              [&state](Attendee *left, Attendee *right) {
                  return roster_less(&state, left, right);
              });
    std::vector<std::string> lines;
    lines.push_back("ROSTER " + eid + " count=" + std::to_string(rows.size()) +
                    " cap=" + std::to_string(state.events[eid].capacity));
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const Player &player = state.players[rows[i]->pid];
        lines.push_back("P " + player.id + " " + player.name + " " +
                        std::to_string(player.tier) + " " +
                        std::to_string(rows[i]->pref));
    }
    return make_ok(lines);
}

std::pair<std::string, int> top_event(State &state) {
    std::string best_id;
    int best_count = -1;
    bool any = false;
    for (std::map<std::string, Event>::iterator it = state.events.begin();
         it != state.events.end(); ++it) {
        int count = party_size(state, it->first);
        if (count > best_count || (count == best_count && any && it->first < best_id)) {
            best_id = it->first;
            best_count = count;
            any = true;
        }
    }
    if (!any) {
        return std::make_pair(std::string("-"), 0);
    }
    return std::make_pair(best_id, best_count);
}
