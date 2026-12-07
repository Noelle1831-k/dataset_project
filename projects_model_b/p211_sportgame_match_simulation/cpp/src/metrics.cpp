#include "common.hpp"

using namespace std;

namespace engine {

i64 accuracy_bp(const SideStats& stats) {
    if (stats.passes == 0) {
        return 0;
    }
    return stats.completed * 10000 / stats.passes;
}

string cards_text(const SideStats& stats) {
    return to_string(stats.yellow) + "," + to_string(stats.red);
}

string format_state(const Match& match) {
    ostringstream out;
    out << "STATE " << match.mid
        << " home=" << match.home
        << " away=" << match.away
        << " venue=" << match.venue
        << " weather=" << match.weather
        << " t=" << match.tick
        << " score=" << match.score[0] << "-" << match.score[1]
        << " shots=" << match.stats[0].shots << "-" << match.stats[1].shots
        << " goals=" << match.stats[0].goals << "-" << match.stats[1].goals
        << " cards=" << cards_text(match.stats[0])
        << "-" << cards_text(match.stats[1]);
    return out.str();
}

string format_score(const Match& match) {
    ostringstream out;
    out << "SCORE " << match.mid
        << " score=" << match.score[0] << "-" << match.score[1]
        << " shots=" << match.stats[0].shots << "-" << match.stats[1].shots
        << " ontarget=" << match.stats[0].ontarget << "-" << match.stats[1].ontarget
        << " pass=" << match.stats[0].completed << "/" << match.stats[0].passes
        << "-" << match.stats[1].completed << "/" << match.stats[1].passes
        << " acc=" << accuracy_bp(match.stats[0]) << "-" << accuracy_bp(match.stats[1])
        << " fouls=" << match.stats[0].fouls << "-" << match.stats[1].fouls
        << " cards=" << cards_text(match.stats[0])
        << "-" << cards_text(match.stats[1]);
    return out.str();
}

i64 mean_goals(const vector<const Match*>& matches) {
    if (matches.empty()) {
        return 0;
    }
    i64 total = 0;
    for (const Match* match : matches) {
        total += match->score[0] + match->score[1];
    }
    return total / static_cast<i64>(2 * matches.size());
}

i64 median_shots(const vector<const Match*>& matches) {
    vector<i64> values;
    for (const Match* match : matches) {
        values.push_back(match->stats[0].shots + match->stats[1].shots);
    }
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    return values[values.size() / 2];
}

i64 percentile_90(const vector<const Match*>& matches) {
    vector<i64> values;
    for (const Match* match : matches) {
        values.push_back(match->stats[0].shots + match->stats[1].shots);
    }
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t index = (9 * values.size() - 1) / 10;
    if (index >= values.size()) {
        index = values.size() - 1;
    }
    return values[index];
}

}  // namespace engine
