#include "common.hpp"

#include <algorithm>

namespace engine {

namespace {

bool comes_before(const Clip &left, const Clip &right,
                  const std::string &key, bool descending) {
    if (key == "id") {
        return descending ? left.id > right.id : left.id < right.id;
    }
    i64 a = 0;
    i64 b = 0;
    if (key == "len") {
        a = left.length_ms();
        b = right.length_ms();
    } else if (key == "start") {
        a = left.start_ms;
        b = right.start_ms;
    } else if (key == "end") {
        a = left.end_ms;
        b = right.end_ms;
    } else if (key == "priority") {
        a = left.priority;
        b = right.priority;
    } else {
        a = left.score_bp;
        b = right.score_bp;
    }
    if (a != b) {
        return descending ? a > b : a < b;
    }
    return left.id < right.id;
}

}  // namespace

FilterResult select_clips(const Registry &registry,
                          const FilterQuery &query) {
    std::vector<Clip> matches;
    for (const Clip &clip : registry.all_clips()) {
        if (query.source != "*" && clip.source != query.source) {
            continue;
        }
        if (clip.length_ms() < query.min_len ||
            clip.length_ms() > query.max_len) {
            continue;
        }
        matches.push_back(clip);
    }
    std::sort(matches.begin(), matches.end(),
              [&query](const Clip &left, const Clip &right) {
                  return comes_before(left, right, query.sort_key,
                                      query.descending);
              });
    const std::size_t total = matches.size();
    if (matches.size() > query.limit) {
        matches.resize(query.limit);
    }
    return FilterResult{total, matches};
}

}  // namespace engine
