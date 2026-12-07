#include "common.hpp"

namespace engine {
using namespace std;

Stats statistics(const vector<int>& values) {
    Stats result;
    if (values.empty()) return result;
    vector<int> ordered = values;
    sort(ordered.begin(), ordered.end());
    int total = 0;
    for (int value : ordered) total += value;
    int count = static_cast<int>(ordered.size());
    result.mean = total / count;
    result.median = ordered[static_cast<size_t>((count - 1) / 2)];
    int index = (9 * count + 9) / 10 - 1;
    if (index >= count) index = count - 1;
    result.p90 = ordered[static_cast<size_t>(index)];
    result.max = ordered.back();
    for (int value : ordered) {
        if (value * 2 < result.mean || value > result.mean * 2) {
            result.outliers += 1;
        }
    }
    return result;
}

int puzzle_score(const Board& board, const Journal& journal) {
    int points = journal.total_points();
    if (board.status == "ESCAPED") points += 100;
    points -= metric_distance(board) * 2;
    points -= board.undos * 3;
    return points < 0 ? 0 : points;
}

string grade_for(int score) {
    if (score >= 160) return "S";
    if (score >= 110) return "A";
    if (score >= 60) return "B";
    return "C";
}

vector<string> render_report(const Board& board, const Journal& journal, int block_count) {
    int score = puzzle_score(board, journal);
    Stats stats = statistics(journal.point_values());
    ostringstream line;
    line << "REPORT moves=" << board.moves << " pushes=" << board.pushes
         << " undos=" << board.undos << " shifts=" << board.shifts
         << " blocks=" << block_count << " distance=" << metric_distance(board)
         << " score=" << score << " mean=" << stats.mean << " median=" << stats.median
         << " p90=" << stats.p90 << " max=" << stats.max
         << " outliers=" << stats.outliers << " status=" << board.status;
    return {line.str(), "GRADE " + grade_for(score)};
}

string render_state_header(const Board& board, int block_count) {
    ostringstream line;
    line << "STATE w=" << board.width << " h=" << board.height
         << " player=" << board.player.first << "," << board.player.second
         << " exit=" << board.exit_pos.first << "," << board.exit_pos.second
         << " status=" << board.status << " moves=" << board.moves
         << " pushes=" << board.pushes << " blocks=" << block_count
         << " distance=" << metric_distance(board);
    return line.str();
}
}
