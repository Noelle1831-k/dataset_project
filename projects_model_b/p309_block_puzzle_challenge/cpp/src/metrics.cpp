#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
i64 mean_value(const vector<i64> &values) {
    i64 total = 0;
    for (i64 value : values) total += value;
    return values.empty() ? 0 : total / static_cast<i64>(values.size());
}

i64 median_value(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t middle = ordered.size() / 2;
    if (ordered.size() % 2 == 1) return ordered[middle];
    return (ordered[middle - 1] + ordered[middle]) / 2;
}

i64 p90_value(const vector<i64> &values) {
    if (values.empty()) return 0;
    vector<i64> ordered = values;
    sort(ordered.begin(), ordered.end());
    size_t rank = static_cast<size_t>((9 * static_cast<i64>(ordered.size()) + 9) / 10);
    return ordered[rank - 1];
}

const vector<string> kStatuses = {"active", "complete", "stuck", "abandoned"};
} // namespace

vector<string> engine::stats(Registry &registry, const Args &args) {
    ensure_keys(args, {"level", "limit"});
    auto level = optional_int(args, "level", 1, 5);
    i64 limit = optional_int(args, "limit", 1, 10).value_or(3);
    vector<Run *> runs;
    for (Run *run : registry.ordered()) {
        if (!level.has_value() || run->level == *level) runs.push_back(run);
    }
    vector<i64> scores;
    i64 moves = 0;
    i64 lines = 0;
    for (Run *run : runs) {
        scores.push_back(run->score);
        moves += run->moves;
        lines += run->lines;
    }
    vector<i64> counts(4, 0);
    for (size_t index = 0; index < kStatuses.size(); ++index) {
        for (Run *run : runs) {
            if (run->status == kStatuses[index]) ++counts[index];
        }
    }
    i64 avg = mean_value(scores);
    i64 maximum = 0;
    for (i64 score : scores) maximum = max(maximum, score);
    ostringstream base;
    base << "STATS runs=" << runs.size() << " active=" << counts[0]
         << " complete=" << counts[1] << " stuck=" << counts[2]
         << " abandoned=" << counts[3] << " moves=" << moves
         << " lines=" << lines << " mean=" << avg
         << " median=" << median_value(scores) << " p90=" << p90_value(scores)
         << " max=" << maximum;
    vector<string> output = {base.str()};
    vector<Run *> outliers;
    for (Run *run : runs) {
        if (run->score > avg * 2) outliers.push_back(run);
    }
    stable_sort(outliers.begin(), outliers.end(), [](Run *a, Run *b) {
        if (a->score != b->score) return a->score > b->score;
        return a->id < b->id;
    });
    for (Run *run : outliers) {
        ostringstream out;
        out << "OUTLIER id=" << run->id << " score=" << run->score;
        output.push_back(out.str());
    }
    vector<Run *> top = leaderboard(registry, level, limit);
    for (size_t index = 0; index < top.size(); ++index) {
        Run *run = top[index];
        ostringstream out;
        out << "TOP rank=" << index + 1 << " id=" << run->id
            << " score=" << run->score << " lines=" << run->lines
            << " level=" << run->level << " status=" << run->status;
        output.push_back(out.str());
    }
    ostringstream end;
    end << "END top=" << top.size();
    output.push_back(end.str());
    return output;
}

vector<string> engine::render_state(const Run &run) {
    vector<string> output;
    ostringstream head;
    head << "RUN id=" << run.id << " level=" << run.level
         << " status=" << run.status << " score=" << run.score
         << " lines=" << run.lines << " moves=" << run.moves
         << " target=" << run.target << " combo=" << run.combo;
    output.push_back(head.str());
    ostringstream hand;
    hand << "HAND slot0=" << run.hand[0] << " slot1=" << run.hand[1]
         << " slot2=" << run.hand[2];
    output.push_back(hand.str());
    i64 filled = 0;
    for (i64 row = 0; row < kBoardSize; ++row) {
        ostringstream line;
        line << "ROW r=" << row << " data=";
        for (i64 col = 0; col < kBoardSize; ++col) {
            int value = run.board[static_cast<size_t>(row)][static_cast<size_t>(col)];
            if (value != 0) ++filled;
            line << (value != 0 ? '#' : '.');
        }
        output.push_back(line.str());
    }
    ostringstream end;
    end << "END board=" << kBoardSize << "x" << kBoardSize
        << " filled=" << filled << " empty=" << kBoardSize * kBoardSize - filled;
    output.push_back(end.str());
    return output;
}
