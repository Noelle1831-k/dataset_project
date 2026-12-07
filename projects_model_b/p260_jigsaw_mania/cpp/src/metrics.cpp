#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

string status_name(const Board& board) {
    return board.complete() ? "complete" : "active";
}

}  // namespace

std::string render_board(const Board& board) {
    ostringstream output;
    output << "BOARD id=" << board.board_id
           << " difficulty=" << board.difficulty
           << " pieces=" << board.pieces
           << " placed=" << board.placed
           << " moves=" << board.moves
           << " elapsed=" << board.elapsed
           << " hints=" << board.hints
           << " status=" << status_name(board)
           << " score=" << board.score()
           << " progress_bp=" << board.progress_bp();
    return output.str();
}

i64 median(std::vector<i64> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    const size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

std::vector<std::string> render_filter(const std::vector<const Board*>& boards) {
    if (boards.empty()) {
        return {"EMPTY"};
    }
    vector<string> lines;
    lines.reserve(boards.size() + 1);
    i64 progress_sum = 0;
    i64 complete = 0;
    vector<i64> scores;
    for (const Board* board : boards) {
        lines.push_back(render_board(*board));
        progress_sum += board->progress_bp();
        if (board->complete()) {
            ++complete;
            scores.push_back(board->score());
        }
    }
    const i64 total = static_cast<i64>(boards.size());
    lines.push_back("TOTAL count=" + to_string(total) +
                    " complete=" + to_string(complete) +
                    " avg_progress_bp=" + to_string(progress_sum / total) +
                    " median_score=" + to_string(median(scores)));
    return lines;
}

std::vector<std::string> render_leaderboard(const std::vector<const Board*>& boards) {
    if (boards.empty()) {
        return {"EMPTY"};
    }
    vector<string> lines;
    lines.reserve(boards.size());
    i64 position = 1;
    for (const Board* board : boards) {
        lines.push_back("RANK pos=" + to_string(position) +
                        " id=" + board->board_id +
                        " score=" + to_string(board->score()) +
                        " elapsed=" + to_string(board->elapsed) +
                        " moves=" + to_string(board->moves));
        ++position;
    }
    return lines;
}

}  // namespace engine
