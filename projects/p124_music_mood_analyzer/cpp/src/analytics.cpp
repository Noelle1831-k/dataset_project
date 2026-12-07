#include "app.hpp"

static const int MOOD_COUNT = 7;

static const char *moodNames[MOOD_COUNT] = {
    "euphoric", "energetic", "happy", "calm", "melancholic", "mellow", "tense"
};

Stats::Stats() : count(0), total(0), mean(0), maximum(0), minimum(0) {
}

int moodCount(const Stats &stats, const std::string &mood) {
    std::map<std::string, int>::const_iterator it = stats.histogram.find(mood);
    if (it == stats.histogram.end()) {
        return 0;
    }
    return it->second;
}

Stats computeStats(const std::vector<Track> &tracks) {
    Stats stats;
    stats.count = (int)tracks.size();
    if (stats.count == 0) {
        for (int index = 0; index < MOOD_COUNT; index += 1) {
            stats.histogram[moodNames[index]] = 0;
        }
        return stats;
    }
    stats.maximum = tracks[0].score;
    stats.minimum = tracks[0].score;
    for (std::size_t index = 0; index < tracks.size(); index += 1) {
        const Track &track = tracks[index];
        stats.total += track.score;
        if (track.score > stats.maximum) {
            stats.maximum = track.score;
        }
        if (track.score < stats.minimum) {
            stats.minimum = track.score;
        }
        stats.histogram[track.mood] += 1;
    }
    stats.mean = (int)(stats.total / (long long)stats.count);
    return stats;
}

std::string formatStats(const Stats &stats) {
    std::string line = "OK STAT " + std::to_string(stats.count);
    line += " " + std::to_string(stats.mean);
    line += " " + std::to_string(stats.maximum);
    line += " " + std::to_string(stats.minimum);
    line += " " + std::to_string(moodCount(stats, "euphoric"));
    line += " " + std::to_string(moodCount(stats, "calm"));
    line += " " + std::to_string(moodCount(stats, "energetic"));
    return line;
}

int spreadOf(const Stats &stats) {
    if (stats.count == 0) {
        return 0;
    }
    if (stats.maximum < stats.minimum) {
        return 0;
    }
    return stats.maximum - stats.minimum;
}

std::string dominantMood(const Stats &stats) {
    std::string winner = "-";
    int best = 0;
    for (int index = 0; index < MOOD_COUNT; index += 1) {
        int count = moodCount(stats, moodNames[index]);
        if (count > best) {
            best = count;
            winner = moodNames[index];
        }
    }
    return winner;
}
