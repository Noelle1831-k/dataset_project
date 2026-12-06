#include "app.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace {

const char *TIER_ORDER[5] = {"NOVICE", "CASUAL", "REGULAR", "VETERAN", "EXPERT"};

}  // namespace

std::string tier_spread(State &state, const std::string &eid) {
    int bucket[5] = {0, 0, 0, 0, 0};
    for (std::size_t i = 0; i < state.attendees.size(); ++i) {
        const Attendee &row = state.attendees[i];
        if (row.eid != eid) {
            continue;
        }
        int tier = state.players[row.pid].tier;
        if (tier >= 1 && tier <= 5) {
            bucket[tier - 1] += 1;
        }
    }
    std::string joined;
    for (int i = 0; i < 5; ++i) {
        if (i > 0) {
            joined += ",";
        }
        joined += std::string(TIER_ORDER[i]) + ":" + std::to_string(bucket[i]);
    }
    return joined;
}

Outcome cmd_stats(State &state, const History &hist) {
    int attendees = static_cast<int>(state.attendees.size());
    int events = static_cast<int>(state.events.size());
    int mean = 0;
    if (events > 0) {
        mean = attendees * 1000 / events;
    }
    std::pair<std::string, int> best = top_event(state);
    std::vector<std::string> lines;
    lines.push_back("STATS events=" + std::to_string(events) +
                    " players=" + std::to_string(state.players.size()) +
                    " games=" + std::to_string(state.games.size()) +
                    " sessions=" + std::to_string(state.sessions.size()) +
                    " attendees=" + std::to_string(attendees));
    lines.push_back("MEAN party_milli=" + std::to_string(mean) +
                    " top_event=" + best.first +
                    " top_count=" + std::to_string(best.second) +
                    " undo_depth=" + std::to_string(history_depth(hist)));
    lines.push_back("TIERS " + (best.first != "-" ? tier_spread(state, best.first)
                                                   : std::string("-")));
    return make_ok(lines);
}
