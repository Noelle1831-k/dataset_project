#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::percentile(const vector<i64>& values, int num) {
    const i64 count = static_cast<i64>(values.size());
    if (count == 0) {
        return 0;
    }
    i64 index = (static_cast<i64>(num) * count + 9) / 10 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index >= count) {
        index = count - 1;
    }
    return values[static_cast<size_t>(index)];
}

i64 engine::median(const vector<i64>& values) {
    const i64 count = static_cast<i64>(values.size());
    if (count == 0) {
        return 0;
    }
    const i64 middle = count / 2;
    if (count % 2 == 1) {
        return values[static_cast<size_t>(middle)];
    }
    return (values[static_cast<size_t>(middle - 1)] +
            values[static_cast<size_t>(middle)]) / 2;
}

i64 engine::mean_bps(i64 total, i64 count) {
    if (count <= 0) {
        return 0;
    }
    return total * 10000 / count;
}

Rollup engine::evaluate_rollup(vector<i64> values) {
    sort(values.begin(), values.end());
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    const i64 count = static_cast<i64>(values.size());
    const i64 mean_units = count > 0 ? total / count : 0;
    i64 outliers = 0;
    for (i64 value : values) {
        const i64 distance = value >= mean_units ? value - mean_units : mean_units - value;
        if (distance > OUTLIER_BAND) {
            outliers += 1;
        }
    }
    Rollup summary;
    summary.count = count;
    summary.sum = total;
    summary.mean_bps = mean_bps(total, count);
    summary.median = median(values);
    summary.p90 = percentile(values, 9);
    summary.spread = count > 0 ? values.back() - values.front() : 0;
    summary.outliers = outliers;
    return summary;
}

vector<string> engine::format_find(const string& nb_id, i64 total, i64 matched,
                                   const vector<Idea>& rows) {
    vector<string> lines;
    lines.push_back("FIND nb=" + nb_id + " total=" + to_string(total) +
                    " matched=" + to_string(matched) + " shown=" + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); ++i) {
        const Idea& idea = rows[i];
        lines.push_back("IDX " + to_string(i + 1) + " id=" + idea.idea_id +
                        " weight=" + to_string(idea.weight) + " label=" + idea.label +
                        " color=" + idea.color + " tool=" + idea.tool +
                        " page=" + idea.page_id);
    }
    return lines;
}

vector<string> engine::format_board(const string& nb_id, const vector<PageScore>& pages,
                                    const Rollup& summary, i64 limit) {
    vector<string> lines;
    lines.push_back("BOARD nb=" + nb_id + " pages=" + to_string(pages.size()) +
                    " ideas=" + to_string(summary.count) + " sum=" + to_string(summary.sum) +
                    " mean_bps=" + to_string(summary.mean_bps) +
                    " median=" + to_string(summary.median) +
                    " p90=" + to_string(summary.p90) +
                    " spread=" + to_string(summary.spread) +
                    " outliers=" + to_string(summary.outliers));
    const i64 shown = min<i64>(limit, static_cast<i64>(pages.size()));
    for (i64 i = 0; i < shown; ++i) {
        const PageScore& row = pages[static_cast<size_t>(i)];
        lines.push_back("PAGE " + to_string(i + 1) + " id=" + row.page_id +
                        " score=" + to_string(row.score) + " ideas=" + to_string(row.count) +
                        " mean_bps=" + to_string(mean_bps(row.score, row.count)) +
                        " order=" + to_string(row.order));
    }
    return lines;
}
