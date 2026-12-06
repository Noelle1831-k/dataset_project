#include "app.hpp"

bool candidate_less(const Candidate &a, const Candidate &b) {
    if (a.gain != b.gain) {
        return a.gain > b.gain;
    }
    if (a.steps != b.steps) {
        return a.steps < b.steps;
    }
    if (a.r1 != b.r1) {
        return a.r1 < b.r1;
    }
    if (a.c1 != b.c1) {
        return a.c1 < b.c1;
    }
    if (a.r2 != b.r2) {
        return a.r2 < b.r2;
    }
    return a.c2 < b.c2;
}

vector<Candidate> collect_candidates(const Game &game) {
    vector<Candidate> result;
    int total = game.rows * game.cols;
    for (int first = 0; first < total; first += 1) {
        int r1 = first / game.cols;
        int c1 = first % game.cols;
        int color = game.board[r1][c1];
        if (color == 0) {
            continue;
        }
        for (int second = first + 1; second < total; second += 1) {
            int r2 = second / game.cols;
            int c2 = second % game.cols;
            if (game.board[r2][c2] != color) {
                continue;
            }
            int steps = shortest_path(game, r1, c1, r2, c2);
            if (steps == 0) {
                continue;
            }
            Candidate item;
            item.r1 = r1 + 1;
            item.c1 = c1 + 1;
            item.r2 = r2 + 1;
            item.c2 = c2 + 1;
            item.color = color;
            item.steps = steps;
            item.gain = 100 + 5 * color + 10 * (steps - 1);
            result.push_back(item);
        }
    }
    return result;
}

vector<string> rank_links(const Game &game, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>{fail_code("ARGS")};
    }
    int limit = 0;
    if (!parse_int_token(tokens[1], limit)) {
        return vector<string>{fail_code("ARG")};
    }
    if (!game.initialized) {
        return vector<string>{fail_code("NOSTATE")};
    }
    if (limit < 1 || limit > 20) {
        return vector<string>{fail_code("K")};
    }
    vector<Candidate> candidates = collect_candidates(game);
    sort(candidates.begin(), candidates.end(), candidate_less);
    int count = limit < static_cast<int>(candidates.size()) ? limit : static_cast<int>(candidates.size());
    vector<string> lines;
    lines.push_back("RANK " + to_string(count));
    for (int i = 0; i < count; i += 1) {
        Candidate item = candidates[i];
        lines.push_back("CAND " + to_string(i + 1) + " " + to_string(item.r1) + " " +
            to_string(item.c1) + " " + to_string(item.r2) + " " + to_string(item.c2) +
            " " + to_string(item.color) + " " + to_string(item.steps) + " " +
            to_string(item.gain));
    }
    return lines;
}
