#include "common.hpp"
using namespace std;
namespace engine {

static bool clip_id_less(const Clip* left, const Clip* right) { return left->id < right->id; }

static i64 clip_sort_value(const Clip* clip, const string& key) {
    if (key == "duration") return clip->duration;
    if (key == "fps") return clip->fps;
    return clip->quality;
}

string srch_query(const Registry& registry, const Args& args) {
    string mode = args.get("mode");
    if (mode == "filter") {
        vector<string> allowed = {"mode", "min_duration", "max_duration", "fps",
            "min_quality", "max_quality", "sort", "order", "limit"};
        if (!lex_only(args, allowed)) return "ERR SYNTAX";
        i64 low = 0, high = 600000, minq = 0, maxq = 1000, limitValue = 20;
        i64 fpsValue = -1;
        bool bad = false;
        if (args.has("min_duration")) bad |= !lex_bounded(args.get("min_duration"), 0, 600000, low);
        if (args.has("max_duration")) bad |= !lex_bounded(args.get("max_duration"), 0, 600000, high);
        if (args.has("min_quality")) bad |= !lex_bounded(args.get("min_quality"), 0, 1000, minq);
        if (args.has("max_quality")) bad |= !lex_bounded(args.get("max_quality"), 0, 1000, maxq);
        if (args.has("fps")) bad |= !lex_bounded(args.get("fps"), 1, 240, fpsValue);
        if (args.has("limit")) bad |= !lex_bounded(args.get("limit"), 1, 100, limitValue);
        if (bad || low > high || minq > maxq) return "ERR ARG";
        string sort = args.get("sort", "id");
        string order = args.get("order", "asc");
        if ((sort != "id" && sort != "duration" && sort != "fps" && sort != "quality")
            || (order != "asc" && order != "desc")) return "ERR ARG";
        vector<const Clip*> matches;
        for (const auto& entry : registry.clips) {
            const Clip& clip = entry.second;
            if (clip.duration >= low && clip.duration <= high && clip.quality >= minq &&
                clip.quality <= maxq && (fpsValue < 0 || clip.fps == fpsValue))
                matches.push_back(&clip);
        }
        stable_sort(matches.begin(), matches.end(), clip_id_less);
        if (sort != "id") {
            stable_sort(matches.begin(), matches.end(), [&](const Clip* a, const Clip* b) {
                i64 av = clip_sort_value(a, sort), bv = clip_sort_value(b, sort);
                return order == "asc" ? av < bv : bv < av;
            });
        } else if (order == "desc") {
            reverse(matches.begin(), matches.end());
        }
        if (static_cast<i64>(matches.size()) > limitValue) matches.resize(limitValue);
        string lines = "OK QUERY mode=filter count=" + to_string(matches.size());
        for (const Clip* clip : matches) lines += "\n" + met_render_clip(*clip);
        return lines;
    }
    if (mode == "rank") {
        if (!lex_only(args, {"mode", "metric", "limit"}) || !args.has("metric"))
            return "ERR SYNTAX";
        string metric = args.get("metric");
        if (metric != "total" && metric != "smooth" && metric != "clips") return "ERR ARG";
        i64 limitValue = 10;
        if (args.has("limit") && !lex_bounded(args.get("limit"), 1, 100, limitValue))
            return "ERR ARG";
        vector<pair<string, i64>> scores;
        for (const auto& entry : registry.projects) {
            const Project& project = entry.second;
            i64 value = metric == "total" ? project.total :
                (metric == "smooth" ? project.smooth : static_cast<i64>(project.clipIds.size()));
            scores.emplace_back(project.id, value);
        }
        stable_sort(scores.begin(), scores.end(),
                    [](const pair<string, i64>& a, const pair<string, i64>& b) {
                        return a.first < b.first;
                    });
        stable_sort(scores.begin(), scores.end(),
                    [](const pair<string, i64>& a, const pair<string, i64>& b) {
                        return a.second > b.second;
                    });
        size_t shown = min<size_t>(scores.size(), static_cast<size_t>(limitValue));
        string lines = "OK QUERY mode=rank metric=" + metric + " count=" + to_string(shown);
        for (size_t i = 0; i < shown; ++i)
            lines += "\n" + met_render_rank(static_cast<int>(i + 1), scores[i].first, scores[i].second);
        return lines;
    }
    if (mode == "stats") {
        if (!lex_only(args, {"mode", "scope", "metric"})) return "ERR SYNTAX";
        string scope = args.get("scope", "clips");
        string metric = args.get("metric", "duration");
        vector<i64> values;
        if (scope == "clips" && (metric == "duration" || metric == "quality")) {
            for (const auto& entry : registry.clips)
                values.push_back(metric == "duration" ? entry.second.duration : entry.second.quality);
        } else if (scope == "projects" && (metric == "total" || metric == "smooth")) {
            for (const auto& entry : registry.projects)
                values.push_back(metric == "total" ? entry.second.total : entry.second.smooth);
        } else return "ERR ARG";
        return met_render_stats(scope, metric, met_summarize(values));
    }
    return "ERR ARG";
}
}
