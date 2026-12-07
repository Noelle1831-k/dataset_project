#include "app.hpp"

int medianScore(std::vector<int> scores) {
    if (scores.empty()) {
        return 0;
    }
    std::sort(scores.begin(), scores.end());
    std::size_t n = scores.size();
    std::size_t mid = n / 2;
    if (n % 2 == 1) {
        return scores[mid];
    }
    return (scores[mid - 1] + scores[mid]) / 2;
}

int busiestZone(const std::map<int, int> &zones) {
    int best = -1;
    int bestCount = 0;
    for (int zone = 0; zone < 24; ++zone) {
        int count = 0;
        std::map<int, int>::const_iterator it = zones.find(zone);
        if (it != zones.end()) {
            count = it->second;
        }
        if (count > bestCount) {
            bestCount = count;
            best = zone;
        }
    }
    return best;
}

std::string cmdStats(World &world, const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        throw AppError{"ARG"};
    }
    int count = static_cast<int>(world.survivors.size());
    int alive = 0;
    int total = 0;
    std::map<int, int> zones;
    std::vector<int> scores;
    for (std::size_t i = 0; i < world.survivors.size(); ++i) {
        const Survivor &s = world.survivors[i];
        total += s.score;
        scores.push_back(s.score);
        if (s.alive) {
            alive += 1;
        }
        std::map<int, int>::iterator it = zones.find(s.zone);
        if (it == zones.end()) {
            zones[s.zone] = 1;
        } else {
            it->second += 1;
        }
    }
    int down = count - alive;
    int avg = 0;
    int median = 0;
    if (count > 0) {
        avg = total / count;
        median = medianScore(scores);
    }
    std::string out = "STATS ";
    out += std::to_string(count) + " " + std::to_string(alive) + " " +
        std::to_string(down) + " " + std::to_string(total) + " " +
        std::to_string(avg) + " " + std::to_string(median) + " " +
        std::to_string(busiestZone(zones)) + " " + std::to_string(world.escaped);
    return out;
}
