#include "app.hpp"

#include <algorithm>

namespace jigsaw {

std::string intToString(int value) {
    return std::to_string(value);
}

std::string joinInts(const std::vector<int> &values, const std::string &sep) {
    std::string out = "";
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            out += sep;
        }
        out += std::to_string(values[i]);
    }
    return out;
}

Stats summarize(const Board &board) {
    Stats stats;
    stats.placed = board.placedCount();
    stats.correct = board.correctCount();
    stats.empty = board.total - stats.placed;
    stats.rot = board.rotationSum();
    return stats;
}

int efficiencyPermille(int correct, int placed) {
    int denominator = placed;
    if (denominator < 1) {
        denominator = 1;
    }
    return (10000 * correct) / denominator;
}

int averageRotation(int rotTotal, int placed) {
    if (placed <= 0) {
        return 0;
    }
    return rotTotal / placed;
}

int medianRotation(const Board &board) {
    std::vector<int> values;
    for (std::size_t i = 0; i < board.pieces.size(); ++i) {
        if (board.pieces[i].placed >= 0) {
            values.push_back(board.pieces[i].rot);
        }
    }
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t n = values.size();
    std::size_t mid = n / 2;
    if (n % 2 == 1) {
        return values[mid];
    }
    return (values[mid - 1] + values[mid]) / 2;
}

int outlierCount(const Board &board, int threshold) {
    int count = 0;
    for (std::size_t i = 0; i < board.pieces.size(); ++i) {
        const Piece &piece = board.pieces[i];
        if (piece.placed < 0) {
            continue;
        }
        if (piece.rot > threshold) {
            count += 1;
        }
    }
    return count;
}

std::vector<std::string> formatStats(const Board &board) {
    Stats stats = summarize(board);
    int best = bestId(board);
    std::vector<int> top = rankDesc(correctIds(board), 5);
    int eff = efficiencyPermille(stats.correct, stats.placed);
    std::vector<std::string> lines;
    std::string header = "STATS placed=" + intToString(stats.placed);
    header += " correct=" + intToString(stats.correct);
    header += " empty=" + intToString(stats.empty);
    header += " rot=" + intToString(stats.rot);
    header += " best=" + intToString(best);
    lines.push_back(header);
    lines.push_back("EFF " + intToString(eff));
    if (!top.empty()) {
        lines.push_back("RANK " + joinInts(top, " "));
    } else {
        lines.push_back("RANK -");
    }
    return lines;
}

std::vector<std::string> renderBoard(const Board &board) {
    std::vector<std::string> lines;
    lines.push_back("BOARD " + intToString(board.rows) + " " + intToString(board.cols));
    for (int row = 0; row < board.rows; ++row) {
        std::string line = "";
        for (int col = 0; col < board.cols; ++col) {
            int idx = row * board.cols + col;
            int owner = board.slots[static_cast<std::size_t>(idx)];
            if (col > 0) {
                line += " ";
            }
            if (owner == 0) {
                line += ".";
            } else {
                line += intToString(owner);
            }
        }
        lines.push_back(line);
    }
    lines.push_back("PLACED " + intToString(board.placedCount()) +
                    " correct " + intToString(board.correctCount()));
    return lines;
}

}  // namespace jigsaw
