#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {
namespace met {

string formatArticle(const Article& article) {
    return "ARTICLE id=" + article.id + " topic=" + article.topic +
           " source=" + article.source + " score=" + to_string(article.score) +
           " quality=" + to_string(article.quality) +
           " freshness=" + to_string(article.freshness) +
           " status=" + article.status;
}

vector<string> reportLines(const Registry& registry) {
    vector<Article> articles = registry.listArticles();
    int live = 0;
    vector<int> qualities;
    i64 total = 0;
    for (const Article& article : articles) {
        if (article.status == "live") ++live;
        qualities.push_back(article.quality);
        total += article.quality;
    }
    int muted = static_cast<int>(articles.size()) - live;
    sort(qualities.begin(), qualities.end());
    i64 average = 0;
    i64 median = 0;
    int low = 0;
    int high = 0;
    if (!qualities.empty()) {
        size_t size = qualities.size();
        average = total * 100 / static_cast<i64>(size);
        size_t middle = size / 2;
        if (size % 2U == 1U) {
            median = static_cast<i64>(qualities[middle]) * 100;
        } else {
            median = static_cast<i64>(qualities[middle - 1] + qualities[middle]) * 5000;
        }
        low = qualities.front();
        high = qualities.back();
    }
    const Article* leader = srch::topArticle(articles);
    pair<string, int> topic = srch::topTopic(registry.topicCounts());
    string leaderId = leader == nullptr ? "-" : leader->id;
    string topicName = topic.first.empty() ? "-" : topic.first;
    return {
        "REPORT articles=" + to_string(articles.size()) + " live=" + to_string(live) +
            " muted=" + to_string(muted) + " users=" + to_string(registry.userCount()) +
            " prefs=" + to_string(registry.prefCount()),
        "QUALITY avg_bp=" + to_string(average) + " median_bp=" + to_string(median) +
            " min=" + to_string(low) + " max=" + to_string(high),
        "TOP_ARTICLE id=" + leaderId,
        "TOPIC name=" + topicName + " count=" + to_string(topic.second),
    };
}

}
}
