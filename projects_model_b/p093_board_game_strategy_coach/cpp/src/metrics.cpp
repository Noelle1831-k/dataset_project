#include "common.hpp"

using namespace std;
using namespace engine;

Summary engine::met_summarize(const BoardResult &board, i64 total_resources, i64 budget) {
    Summary summary;
    summary.count = static_cast<int>(board.ranked.size());
    if (summary.count > 0) {
        i64 total = 0;
        for (const Ranked &entry : board.ranked) total += entry.score;
        const i64 divisor = static_cast<i64>(summary.count);
        summary.mean = total / divisor;
        summary.median = board.ranked[static_cast<size_t>((summary.count - 1) / 2)].score;
        summary.max_score = board.ranked.front().score;
    }
    summary.used = budget > 0 ? total_resources * 10000 / budget : 0;
    return summary;
}

string engine::met_header(int total, int shown, const Summary &summary) {
    return "LEADERBOARD total=" + to_string(total) + " shown=" + to_string(shown) +
           " mean=" + to_string(summary.mean) + " median=" + to_string(summary.median) +
           " max=" + to_string(summary.max_score) + " used=" + to_string(summary.used);
}

vector<string> engine::met_rows(const vector<Ranked> &ranked, i64 target) {
    vector<string> lines;
    for (size_t index = 0; index < ranked.size(); ++index) {
        const Player &player = ranked[index].player;
        Advice advice = dom_advise(player, target);
        lines.push_back("RANK rank=" + to_string(index + 1) + " id=" + player.ident +
                        " score=" + to_string(ranked[index].score) +
                        " status=" + dom_status(player, target) + " action=" + advice.action);
    }
    lines.push_back("END");
    return lines;
}
