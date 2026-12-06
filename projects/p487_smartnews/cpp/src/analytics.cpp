#include "app.hpp"

int integerMean(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

std::string pickTop(const std::map<std::string, int> &counts) {
    std::string bestKey;
    int bestCount = 0;
    bool hasBest = false;
    std::map<std::string, int>::const_iterator it = counts.begin();
    while (it != counts.end()) {
        int count = it->second;
        if (!hasBest || count > bestCount) {
            bestKey = it->first;
            bestCount = count;
            hasBest = true;
        } else if (count == bestCount && hasBest && it->first < bestKey) {
            bestKey = it->first;
        }
        ++it;
    }
    if (!hasBest) {
        return "-";
    }
    return bestKey;
}

static int qualityTotal(const Catalog &catalog) {
    int total = 0;
    std::map<std::string, Article>::const_iterator it = catalog.articles.begin();
    while (it != catalog.articles.end()) {
        total += it->second.quality;
        ++it;
    }
    return total;
}

static int freshTotal(const Catalog &catalog) {
    int total = 0;
    std::map<std::string, Article>::const_iterator it = catalog.articles.begin();
    while (it != catalog.articles.end()) {
        total += it->second.freshness;
        ++it;
    }
    return total;
}

std::string formatStats(const Catalog &catalog) {
    int count = articleCount(catalog);
    std::map<std::string, int> topicCounts = countByTopic(catalog);
    std::map<std::string, int> authorCounts = countByAuthor(catalog);
    int avgQuality = integerMean(qualityTotal(catalog), count);
    int avgFresh = integerMean(freshTotal(catalog), count);
    std::string topTopic = "-";
    std::string topAuthor = "-";
    if (count > 0) {
        topTopic = pickTop(topicCounts);
        topAuthor = pickTop(authorCounts);
    }
    std::string text = "STATS articles=" + std::to_string(count);
    text += " topics=" + std::to_string(static_cast<int>(topicCounts.size()));
    text += " authors=" + std::to_string(static_cast<int>(authorCounts.size()));
    text += " prefs=" + std::to_string(prefCount(catalog));
    text += " reads=" + std::to_string(totalReads(catalog));
    text += " avg_quality=" + std::to_string(avgQuality);
    text += " avg_fresh=" + std::to_string(avgFresh);
    text += " top_topic=" + topTopic;
    text += " top_author=" + topAuthor;
    return text;
}
