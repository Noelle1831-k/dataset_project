#include "common.hpp"
using namespace std;
using namespace engine;

vector<FeedRow> engine::build_feed(Registry& registry, const map<string, i64>& prefs,
                                   const string& topic, const string& source, int limit) {
    vector<FeedRow> rows;
    for (const Article& article : registry.values()) {
        if (topic != "*" && article.topic != topic) continue;
        if (source != "*" && article.source != source) continue;
        i64 preference = 0;
        auto found = prefs.find(article.topic);
        if (found != prefs.end()) preference = found->second;
        rows.push_back({article, article_score(article, preference)});
    }
    sort(rows.begin(), rows.end(), [](const FeedRow& left, const FeedRow& right) {
        if (left.score != right.score) return left.score > right.score;
        if (left.article.quality != right.article.quality) return left.article.quality > right.article.quality;
        if (left.article.length != right.article.length) return left.article.length < right.article.length;
        return left.article.id < right.article.id;
    });
    if (static_cast<int>(rows.size()) > limit) rows.resize(static_cast<size_t>(limit));
    return rows;
}

vector<string> engine::render_feed(Registry& registry, const map<string, i64>& prefs,
                                   const string& topic, const string& source, int limit) {
    vector<FeedRow> rows = build_feed(registry, prefs, topic, source, limit);
    vector<string> lines;
    lines.push_back("FEED count=" + to_string(rows.size()) + " topic=" + topic + " source=" + source);
    for (size_t index = 0; index < rows.size(); ++index) {
        const Article& article = rows[index].article;
        lines.push_back("RANK pos=" + to_string(index + 1) + " id=" + article.id
            + " topic=" + article.topic + " source=" + article.source
            + " quality=" + to_string(article.quality) + " length=" + to_string(article.length)
            + " score=" + to_string(rows[index].score));
    }
    lines.push_back("END FEED");
    return lines;
}
