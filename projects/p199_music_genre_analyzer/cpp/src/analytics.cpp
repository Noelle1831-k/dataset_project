#include "app.hpp"

int averageValue(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

Stats computeStats(Store &store) {
    Stats stats;
    stats.count = store.count();
    stats.topGenre = "NONE";
    stats.topCount = 0;
    stats.avgBpm = 0;
    stats.avgEnergy = 0;
    stats.avgAcoustic = 0;
    stats.avgValence = 0;
    stats.avgDuration = 0;
    stats.avgConfidence = 0;
    if (stats.count == 0) {
        return stats;
    }
    long long totalBpm = 0;
    long long totalEnergy = 0;
    long long totalAcoustic = 0;
    long long totalValence = 0;
    long long totalDuration = 0;
    long long totalConfidence = 0;
    std::vector<QueryItem> items = allPredictions(store, classify);
    for (size_t i = 0; i < items.size(); i += 1) {
        totalBpm += items[i].track.bpm;
        totalEnergy += items[i].track.energy;
        totalAcoustic += items[i].track.acoustic;
        totalValence += items[i].track.valence;
        totalDuration += items[i].track.duration;
        totalConfidence += items[i].prediction.confidence;
    }
    int count = stats.count;
    stats.avgBpm = static_cast<int>(totalBpm / count);
    stats.avgEnergy = static_cast<int>(totalEnergy / count);
    stats.avgAcoustic = static_cast<int>(totalAcoustic / count);
    stats.avgValence = static_cast<int>(totalValence / count);
    stats.avgDuration = static_cast<int>(totalDuration / count);
    stats.avgConfidence = static_cast<int>(totalConfidence / count);
    std::map<std::string, int> counts = countsByGenre(store, classify);
    topGenre(counts, stats.topGenre, stats.topCount);
    return stats;
}

std::string formatStats(const Stats &stats) {
    return "STATS " + std::to_string(stats.count) + " " +
           std::to_string(stats.avgBpm) + " " +
           std::to_string(stats.avgEnergy) + " " +
           std::to_string(stats.avgAcoustic) + " " +
           std::to_string(stats.avgValence) + " " +
           std::to_string(stats.avgDuration) + " " +
           stats.topGenre + " " + std::to_string(stats.topCount) + " " +
           std::to_string(stats.avgConfidence);
}
