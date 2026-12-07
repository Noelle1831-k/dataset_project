#include "common.hpp"
using namespace std;
using namespace engine;

Metrics engine::compute_metrics(Registry& registry) {
    Metrics result;
    vector<Article> articles = registry.values();
    if (articles.empty()) return result;
    vector<i64> qualities;
    i64 total = 0;
    set<string> sources;
    map<string, i64> topic_counts;
    for (const Article& article : articles) {
        qualities.push_back(article.quality);
        total += article.quality;
        result.words += article.length;
        sources.insert(article.source);
        topic_counts[article.topic] += 1;
    }
    sort(qualities.begin(), qualities.end());
    size_t count = qualities.size();
    result.articles = static_cast<i64>(count);
    result.topics = static_cast<i64>(topic_counts.size());
    result.sources = static_cast<i64>(sources.size());
    result.mean = total / static_cast<i64>(count);
    if (count % 2 == 1) {
        result.median = qualities[count / 2];
    } else {
        result.median = (qualities[count / 2 - 1] + qualities[count / 2]) / 2;
    }
    i64 rank = static_cast<i64>((90 * count + 99) / 100) - 1;
    if (rank < 0) rank = 0;
    result.p90 = qualities[static_cast<size_t>(rank)];
    i64 best_count = -1;
    for (const auto& entry : topic_counts) {
        if (entry.second > best_count) {
            best_count = entry.second;
            result.top = entry.first;
        }
    }
    return result;
}

vector<string> engine::render_report(Registry& registry, const map<string, i64>& prefs) {
    Metrics data = compute_metrics(registry);
    i64 best = 0;
    for (const Article& article : registry.values()) {
        i64 preference = 0;
        auto found = prefs.find(article.topic);
        if (found != prefs.end()) preference = found->second;
        best = max(best, article_score(article, preference));
    }
    string line = "REPORT articles=" + to_string(data.articles) + " topics=" + to_string(data.topics)
        + " sources=" + to_string(data.sources) + " mean=" + to_string(data.mean)
        + " median=" + to_string(data.median) + " p90=" + to_string(data.p90)
        + " top=" + data.top + " words=" + to_string(data.words) + " best=" + to_string(best);
    return {line, "END REPORT"};
}
