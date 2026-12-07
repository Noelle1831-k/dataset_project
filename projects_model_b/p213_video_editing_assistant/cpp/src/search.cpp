#include "common.hpp"

using namespace std;
using namespace engine;

static i64 compare_id(const string &left, const string &right) {
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

static vector<Clip> order_clips(const vector<Clip> &clips, const string &sort_key,
                                bool descending) {
    vector<Clip> ordered = clips;
    stable_sort(ordered.begin(), ordered.end(), [&](const Clip &left, const Clip &right) {
        if (sort_key == "id") {
            const i64 cmp = compare_id(left.id, right.id);
            return descending ? cmp > 0 : cmp < 0;
        }
        const i64 lv = sort_key == "duration" ? left.dur
            : (sort_key == "quality" ? left.quality : left.score);
        const i64 rv = sort_key == "duration" ? right.dur
            : (sort_key == "quality" ? right.quality : right.score);
        if (lv != rv) return descending ? lv > rv : lv < rv;
        return compare_id(left.id, right.id) < 0;
    });
    return ordered;
}

string engine::clip_row(const Clip &clip) {
    return "ROW id=" + clip.id + " dur=" + to_string(clip.dur)
        + " quality=" + to_string(clip.quality) + " motion=" + to_string(clip.motion)
        + " tilt=" + to_string(clip.tilt) + " score=" + to_string(clip.score)
        + " action=" + clip.action;
}

vector<string> engine::filter_lines(const vector<Clip> &clips,
                                    const FilterOptions &options) {
    if (find(SORTS.begin(), SORTS.end(), options.sort_key) == SORTS.end()
        || options.limit < 0) {
        throw ProtocolError{"ARG"};
    }
    vector<Clip> selected;
    for (const Clip &clip : clips) {
        if (clip.quality < options.qmin || clip.quality > options.qmax) continue;
        if (clip.dur > options.dmax) continue;
        if (!options.action.empty() && clip.action != options.action) continue;
        selected.push_back(clip);
    }
    vector<Clip> ordered = order_clips(selected, options.sort_key, options.descending);
    if (static_cast<i64>(ordered.size()) > options.limit) {
        ordered.resize(static_cast<size_t>(options.limit));
    }
    vector<string> lines = {"COUNT " + to_string(ordered.size())};
    for (const Clip &clip : ordered) lines.push_back(clip_row(clip));
    return lines;
}

vector<string> engine::leaderboard(const vector<Clip> &clips, i64 limit,
                                   const string &metric, bool descending) {
    if (find(METRICS.begin(), METRICS.end(), metric) == METRICS.end()) {
        throw ProtocolError{"ARG"};
    }
    const string key = metric == "duration" ? "duration" : metric;
    vector<Clip> ordered = order_clips(clips, key, descending);
    if (static_cast<i64>(ordered.size()) > limit) {
        ordered.resize(static_cast<size_t>(limit));
    }
    vector<string> lines;
    for (size_t index = 0; index < ordered.size(); ++index) {
        const Clip &clip = ordered[index];
        const i64 value = metric == "duration" ? clip.dur
            : (metric == "quality" ? clip.quality : clip.score);
        lines.push_back("RANK rank=" + to_string(index + 1) + " id=" + clip.id
                        + " value=" + to_string(value));
    }
    return lines;
}

bool engine::is_action(const string &value) {
    return find(ACTIONS.begin(), ACTIONS.end(), value) != ACTIONS.end();
}
