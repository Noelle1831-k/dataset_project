#include "app.hpp"

#include <set>
#include <sstream>

using namespace std;

string stats_line(const Game &game) {
    long long total_ticks = 0;
    long long total_moves = 0;
    int best_ticks = 0;
    int worst_ticks = 0;
    set<int> levels;
    for (const Run &run : game.runs) {
        levels.insert(run.level);
        total_ticks += run.ticks;
        total_moves += run.moves;
        if (best_ticks == 0 || run.ticks < best_ticks) {
            best_ticks = run.ticks;
        }
        if (run.ticks > worst_ticks) {
            worst_ticks = run.ticks;
        }
    }
    long long average = 0;
    if (!game.runs.empty()) {
        average = total_ticks / static_cast<long long>(game.runs.size());
    }
    ostringstream out;
    out << "STATS runs=" << game.runs.size() << " completed_levels=" << levels.size()
        << " total_ticks=" << total_ticks << " total_moves=" << total_moves
        << " avg_ticks=" << average << " best_ticks=" << best_ticks
        << " worst_ticks=" << worst_ticks;
    return out.str();
}
