#include "common.hpp"

using namespace std;
using namespace engine;

Stats engine::met_compute(const vector<Link> &links) {
    Stats stats;
    stats.count = static_cast<int>(links.size());
    if (links.empty()) return stats;
    vector<i64> scores;
    i64 total = 0;
    for (const Link &link : links) {
        scores.push_back(link.score);
        total += link.score;
    }
    stats.mean = total / stats.count;
    sort(scores.begin(), scores.end());
    size_t middle = scores.size() / 2;
    stats.median = (scores[(scores.size() - 1) / 2] + scores[middle]) / 2;
    size_t p90_index = static_cast<size_t>(((static_cast<i64>(scores.size()) - 1) * 90 + 99) / 100);
    stats.p90 = scores[p90_index];
    i64 squares = 0;
    for (i64 value : scores) {
        i64 diff = value - stats.mean;
        squares += diff * diff;
    }
    stats.spread = squares / stats.count;
    for (i64 value : scores) {
        i64 diff = value - stats.mean;
        if (diff > 0 && diff * diff > 4 * stats.spread) ++stats.outliers;
    }
    const Link *best = &links.front();
    for (const Link &link : links) {
        if (link.score > best->score ||
            (link.score == best->score && link.size > best->size) ||
            (link.score == best->score && link.size == best->size && link.seq < best->seq)) {
            best = &link;
        }
    }
    stats.best_id = best->id;
    stats.best_score = best->score;
    return stats;
}

vector<string> engine::met_render_eval(const Board &board, const Registry &registry, const Stats &stats) {
    int empty = dom_empty_count(board);
    ostringstream first;
    first << "EVAL score=" << board.score << " target=" << board.target
          << " passed=" << (board.score >= board.target ? 1 : 0)
          << " remaining=" << board.rows * board.cols - empty
          << " empty=" << empty << " chains=" << registry.count()
          << " cleared=" << board.cleared;
    ostringstream second;
    second << "STATS count=" << stats.count << " mean=" << stats.mean
           << " median=" << stats.median << " p90=" << stats.p90
           << " spread=" << stats.spread << " outliers=" << stats.outliers
           << " best_id=" << stats.best_id << " best_score=" << stats.best_score;
    return {first.str(), second.str()};
}

vector<string> engine::met_render_state(const Board &board, const Registry &registry) {
    int empty = dom_empty_count(board);
    ostringstream first;
    first << "STATE rows=" << board.rows << " cols=" << board.cols
          << " level=" << board.level << " colors=" << board.colors
          << " moves=" << board.moves << " score=" << board.score
          << " target=" << board.target << " combo=" << board.combo
          << " cleared=" << board.cleared << " chains=" << registry.count()
          << " empty=" << empty << " prev="
          << (board.prev_color == 0 ? string("NONE") : to_string(board.prev_color));
    vector<string> lines{first.str()};
    for (int row = 0; row < board.rows; ++row) {
        ostringstream line;
        line << "ROW r=" << row + 1 << " cells=";
        for (int col = 0; col < board.cols; ++col) {
            if (col > 0) line << ',';
            line << board.grid[row][col];
        }
        lines.push_back(line.str());
    }
    return lines;
}
