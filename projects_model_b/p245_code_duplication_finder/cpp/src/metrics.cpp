#include "common.hpp"

#include <set>

using namespace std;

namespace engine {

i64 percentile_scaled(const vector<int> &ordered, int count) {
    int index = (95 * count + 99) / 100 - 1;
    if (index < 0) index = 0;
    if (index > count - 1) index = count - 1;
    return static_cast<i64>(ordered[static_cast<size_t>(index)]) * 100;
}

vector<string> summarize(const vector<SourceFile> &files,
                         const vector<Block> &blocks) {
    vector<int> lengths;
    i64 dup_tokens = 0;
    for (const Block &block : blocks) {
        lengths.push_back(block.length);
        dup_tokens += static_cast<i64>(block.length);
    }
    i64 total_tokens = 0;
    for (const SourceFile &file : files) {
        total_tokens += static_cast<i64>(file.token_ids.size());
    }
    i64 rate = total_tokens > 0 ? dup_tokens * 10000 / total_tokens : 0;
    if (rate > 10000) rate = 10000;
    const int count = static_cast<int>(lengths.size());
    i64 mean = 0;
    i64 median = 0;
    i64 p95 = 0;
    i64 maxlen = 0;
    if (count > 0) {
        vector<int> ordered = lengths;
        sort(ordered.begin(), ordered.end());
        mean = dup_tokens * 100 / count;
        if (count % 2 == 1) {
            median = static_cast<i64>(ordered[static_cast<size_t>(count / 2)]) * 100;
        } else {
            const i64 sum = static_cast<i64>(ordered[static_cast<size_t>(count / 2 - 1)]) +
                            static_cast<i64>(ordered[static_cast<size_t>(count / 2)]);
            median = sum * 100 / 2;
        }
        p95 = percentile_scaled(ordered, count);
        maxlen = static_cast<i64>(ordered.back());
    }
    set<string> hit;
    for (const Block &block : blocks) {
        hit.insert(block.a_name);
        hit.insert(block.b_name);
    }
    ostringstream out;
    out << "OK METRICS files=" << files.size()
        << " tokens=" << total_tokens
        << " blocks=" << count
        << " dup_tokens=" << dup_tokens
        << " rate=" << rate
        << " mean=" << mean
        << " median=" << median
        << " p95=" << p95
        << " maxlen=" << maxlen
        << " files_hit=" << hit.size();
    return {out.str()};
}

}  // namespace engine
