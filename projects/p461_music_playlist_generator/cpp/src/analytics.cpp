#include "app.hpp"

int median_duration(std::vector<int> durations) {
    if (durations.empty()) {
        return 0;
    }
    std::sort(durations.begin(), durations.end());
    size_t size = durations.size();
    if (size % 2 == 1) {
        return durations[size / 2];
    }
    return (durations[size / 2 - 1] + durations[size / 2]) / 2;
}

std::string top_genre(const std::vector<Song> &songs) {
    std::map<std::string, int> counts;
    for (size_t i = 0; i < songs.size(); i += 1) {
        counts[songs[i].genre] += 1;
    }
    std::string best = "-";
    int best_count = 0;
    for (std::map<std::string, int>::iterator it = counts.begin();
         it != counts.end(); ++it) {
        if (it->second > best_count) {
            best_count = it->second;
            best = it->first;
        }
    }
    return best;
}

std::string cmd_stats(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    std::vector<Song> songs;
    std::vector<int> durations;
    long total_energy = 0;
    for (std::map<std::string, Song>::iterator it = store.songs.begin();
         it != store.songs.end(); ++it) {
        songs.push_back(it->second);
        durations.push_back(it->second.dur);
        total_energy += it->second.energy;
    }
    int mean_energy = 0;
    if (!songs.empty()) {
        mean_energy = (int)(total_energy / (long)songs.size());
    }
    int median = median_duration(durations);
    std::string genre = top_genre(songs);
    return "STATS songs=" + std::to_string(songs.size()) +
           " playlists=" + std::to_string(store.playlists.size()) +
           " mean_energy=" + std::to_string(mean_energy) +
           " median_dur=" + std::to_string(median) +
           " top_genre=" + genre;
}
