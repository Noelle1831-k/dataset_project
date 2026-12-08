#include "common.hpp"

using namespace std;

namespace engine {
CatalogStats collect_stats(const vector<Game>& games) {
    CatalogStats stats;
    stats.total = games.size();
    if (games.empty()) return stats;
    vector<int> minutes;
    minutes.reserve(games.size());
    set<string> themes;
    long long min_players = 0;
    long long max_players = 0;
    long long minute_sum = 0;
    long long complexity_sum = 0;
    long long rating_sum = 0;
    for (const Game& game : games) {
        minutes.push_back(game.minutes);
        min_players += game.min_players;
        max_players += game.max_players;
        minute_sum += game.minutes;
        complexity_sum += game.complexity;
        rating_sum += game.rating;
        for (const string& theme : game.themes) themes.insert(theme);
        stats.max_complexity = max(stats.max_complexity, game.complexity);
    }
    sort(minutes.begin(), minutes.end());
    size_t middle = games.size() / 2;
    stats.median_minutes = games.size() % 2 == 0
        ? (minutes[middle - 1] + minutes[middle]) / 2 : minutes[middle];
    long long count = static_cast<long long>(games.size());
    stats.theme_count = themes.size();
    stats.avg_min_players = static_cast<int>(min_players / count);
    stats.avg_max_players = static_cast<int>(max_players / count);
    stats.avg_minutes = static_cast<int>(minute_sum / count);
    stats.avg_complexity_x100 = static_cast<int>((complexity_sum * 100) / count);
    stats.avg_rating_x100 = static_cast<int>((rating_sum * 100) / count);
    return stats;
}

string render_themes(const vector<string>& themes) {
    if (themes.empty()) return "-";
    string joined;
    for (size_t index = 0; index < themes.size(); ++index) {
        if (index != 0) joined += ",";
        joined += themes[index];
    }
    return joined;
}

string render_stats(const CatalogStats& stats) {
    ostringstream out;
    out << "OK STATS total=" << stats.total
        << " theme_count=" << stats.theme_count
        << " avg_min_players=" << stats.avg_min_players
        << " avg_max_players=" << stats.avg_max_players
        << " avg_minutes=" << stats.avg_minutes
        << " median_minutes=" << stats.median_minutes
        << " avg_complexity_x100=" << stats.avg_complexity_x100
        << " avg_rating_x100=" << stats.avg_rating_x100
        << " max_complexity=" << stats.max_complexity;
    return out.str();
}

string render_pref(const Preferences& pref) {
    ostringstream out;
    out << "OK PREF players=" << pref.players << " minutes=" << pref.minutes
        << " complexity=" << pref.complexity << " themes=" << render_themes(pref.themes)
        << " top=" << pref.top;
    return out.str();
}

string render_game(int rank, const Game& game, int score) {
    ostringstream out;
    out << "GAME rank=" << rank << " id=" << game.id << " name=" << game.name
        << " score=" << score << " players=" << game.min_players << "-" << game.max_players
        << " minutes=" << game.minutes << " complexity=" << game.complexity
        << " themes=" << render_themes(game.themes) << " rating=" << game.rating;
    return out.str();
}
}
