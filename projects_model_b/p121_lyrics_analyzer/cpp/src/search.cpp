#include "common.hpp"

using namespace std;
using namespace engine;

Filters engine::build_filters(const Pairs &pairs) {
    Filters filters;
    auto genre = pairs.find("genre");
    if (genre != pairs.end()) {
        string value = lower_text(genre->second);
        if (!is_valid_genre(value)) {
            throw EngineError("BAD_GENRE");
        }
        filters.has_genre = true;
        filters.genre = value;
    }
    auto status = pairs.find("status");
    if (status != pairs.end()) {
        string value = upper_text(status->second);
        if (!is_valid_status(value)) {
            throw EngineError("BAD_STATUS");
        }
        filters.has_status = true;
        filters.status = value;
    }
    auto floor = pairs.find("min_bpm");
    if (floor != pairs.end()) {
        i64 value = 0;
        if (decode_int(floor->second, value) != Status::Ok) {
            throw EngineError("BAD_BPM");
        }
        filters.has_min_bpm = true;
        filters.min_bpm = value;
    }
    return filters;
}

bool engine::matches(const Song &song, const Filters &filters) {
    if (filters.has_genre && song.genre != filters.genre) {
        return false;
    }
    if (filters.has_status && song.status != filters.status) {
        return false;
    }
    if (filters.has_min_bpm && song.bpm < filters.min_bpm) {
        return false;
    }
    return true;
}

vector<const Song *> engine::select(const Repository &repo, const Filters &filters) {
    vector<const Song *> chosen;
    for (const Song *song : repo.values()) {
        if (matches(*song, filters)) {
            chosen.push_back(song);
        }
    }
    return chosen;
}

vector<pair<i64, string>> engine::rank(const vector<const Song *> &songs,
                                       const string &metric, size_t top) {
    vector<pair<i64, string>> scored;
    for (const Song *song : songs) {
        scored.emplace_back(metric_value(*song, metric), song->sid);
    }
    std::sort(scored.begin(), scored.end(),
              [](const pair<i64, string> &left, const pair<i64, string> &right) {
                  if (left.first != right.first) {
                      return left.first > right.first;
                  }
                  return left.second < right.second;
              });
    if (scored.size() > top) {
        scored.resize(top);
    }
    return scored;
}

vector<string> engine::leaderboard(const Repository &repo, const Pairs &pairs) {
    for (const char *key : {"metric", "top"}) {
        if (pairs.find(key) == pairs.end()) {
            return {"ERR MISSING_ARG"};
        }
    }
    const string metric = lower_text(pairs.at("metric"));
    if (find(METRICS.begin(), METRICS.end(), metric) == METRICS.end()) {
        return {"ERR BAD_METRIC"};
    }
    i64 top = 0;
    if (decode_int(pairs.at("top"), top) != Status::Ok) {
        return {"ERR BAD_ARG"};
    }
    if (top < 1 || top > 50) {
        return {"ERR BAD_ARG"};
    }
    Filters filters;
    try {
        filters = build_filters(pairs);
    } catch (const EngineError &err) {
        return {"ERR " + err.code};
    }
    auto ranked = engine::rank(select(repo, filters), metric, static_cast<size_t>(top));
    return render_leaderboard(metric, ranked);
}
