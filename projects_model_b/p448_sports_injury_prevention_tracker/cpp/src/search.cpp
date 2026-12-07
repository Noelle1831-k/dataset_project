#include "common.hpp"
using namespace std;
using namespace engine;

static bool known_sport(const string& sport) {
    static const vector<string> sports = {"running", "soccer", "basketball",
                                          "swimming", "cycling", "tennis"};
    return find(sports.begin(), sports.end(), sport) != sports.end();
}

bool engine::filter_episodes(const Repository& repository, const Args& args,
                             vector<string>& lines) {
    if (!unknown_arg(args, {"sport", "status", "min_severity"}).empty()) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    bool has_sport = args.count("sport") > 0;
    string sport;
    if (has_sport) {
        sport = args.at("sport");
        for (char& character : sport) {
            character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
        }
        if (!known_sport(sport)) {
            lines.push_back("ERR BAD_SPORT");
            return false;
        }
    }
    bool has_status = args.count("status") > 0;
    string status;
    if (has_status) {
        status = args.at("status");
        for (char& character : status) {
            character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
        }
        if (status != "open" && status != "rehab" && status != "cleared") {
            lines.push_back("ERR BAD_STATUS");
            return false;
        }
    }
    i64 minimum = 1;
    string error = as_int(args, "min_severity", 1, 5, false, minimum);
    if (!error.empty()) {
        lines.push_back("ERR " + error);
        return false;
    }
    vector<Episode> selected;
    for (const Episode& episode : repository.all_episodes()) {
        const Athlete* athlete = repository.athlete(episode.athlete_id);
        if (athlete == nullptr) {
            continue;
        }
        if (has_sport && athlete->sport != sport) {
            continue;
        }
        if (has_status && status_for(episode.progress) != status) {
            continue;
        }
        if (episode.severity < minimum) {
            continue;
        }
        selected.push_back(episode);
    }
    sort(selected.begin(), selected.end(), [](const Episode& left, const Episode& right) {
        if (left.severity != right.severity) {
            return left.severity > right.severity;
        }
        if (left.days != right.days) {
            return left.days > right.days;
        }
        return left.episode_id < right.episode_id;
    });
    lines.push_back("OK FILTER count=" + to_string(selected.size()));
    for (const Episode& episode : selected) {
        lines.push_back(format_episode(episode));
    }
    return true;
}

bool engine::leaderboard(const Repository& repository, const Args& args,
                         vector<string>& lines) {
    if (!unknown_arg(args, {"top", "sport"}).empty()) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    i64 top = 0;
    string error = as_int(args, "top", 1, 20, true, top);
    if (!error.empty()) {
        lines.push_back("ERR " + error);
        return false;
    }
    bool has_sport = args.count("sport") > 0;
    string sport;
    if (has_sport) {
        sport = args.at("sport");
        for (char& character : sport) {
            character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
        }
        if (!known_sport(sport)) {
            lines.push_back("ERR BAD_SPORT");
            return false;
        }
    }
    struct Row {
        Athlete athlete;
        i64 score;
        Summary stats;
    };
    vector<Row> ranked;
    for (const Athlete& athlete : repository.all_athletes()) {
        if (has_sport && athlete.sport != sport) {
            continue;
        }
        vector<Episode> episodes = repository.episodes_for(athlete.athlete_id);
        ranked.push_back({athlete, prevention_score(athlete, episodes), summarize(episodes)});
    }
    sort(ranked.begin(), ranked.end(), [](const Row& left, const Row& right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.athlete.athlete_id < right.athlete.athlete_id;
    });
    size_t chosen = min(ranked.size(), static_cast<size_t>(top));
    lines.push_back("OK LEADERBOARD count=" + to_string(chosen));
    for (size_t index = 0; index < chosen; ++index) {
        lines.push_back(format_rank(static_cast<i64>(index + 1), ranked[index].athlete.athlete_id,
                                    ranked[index].score, ranked[index].stats));
    }
    return true;
}
