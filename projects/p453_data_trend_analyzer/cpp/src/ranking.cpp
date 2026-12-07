#include "app.hpp"

#include <algorithm>
#include <sstream>

using namespace std;

namespace app {

vector<RankEntry> rank_entries(const Store &store, Direction direction,
                               size_t limit) {
    vector<RankEntry> entries;
    for (const Series *series : store.ordered()) {
        Trend trend = trend_metrics(*series, 0);
        if (!query_accepts(trend.score, direction)) {
            continue;
        }
        RankEntry entry;
        entry.series = series;
        entry.trend = trend;
        entries.push_back(entry);
    }
    sort(entries.begin(), entries.end(), [direction](const RankEntry &left,
                                                     const RankEntry &right) {
        if (left.trend.score != right.trend.score) {
            if (direction == DIR_DOWN) {
                return left.trend.score < right.trend.score;
            }
            return left.trend.score > right.trend.score;
        }
        if (left.trend.vol != right.trend.vol) {
            return left.trend.vol < right.trend.vol;
        }
        return left.series->id < right.series->id;
    });
    if (entries.size() > limit) {
        entries.resize(limit);
    }
    return entries;
}

string format_row(size_t index, const RankEntry &entry) {
    ostringstream output;
    output << "ROW " << index << " " << entry.series->id << " "
           << entry.series->name << " score=" << entry.trend.score
           << " vol=" << entry.trend.vol;
    return output.str();
}

}  // namespace app
