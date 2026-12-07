#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool filteredHarder(const Article& left, const Article& right) {
    if (left.score != right.score) return left.score > right.score;
    if (left.quality != right.quality) return left.quality > right.quality;
    return left.id < right.id;
}

bool rankedHarder(const Ranked& left, const Ranked& right) {
    if (left.relevance != right.relevance) return left.relevance > right.relevance;
    if (left.article.quality != right.article.quality) {
        return left.article.quality > right.article.quality;
    }
    return left.article.id < right.article.id;
}

string keyFor(const string& user, const string& topic) {
    return user + "\x1f" + topic;
}

}

namespace engine {
namespace srch {

vector<Article> filterArticles(const vector<Article>& articles, const FilterSpec& spec) {
    vector<Article> selected;
    for (const Article& article : articles) {
        if (spec.has_topic && article.topic != spec.topic) continue;
        if (spec.has_source && article.source != spec.source) continue;
        if (spec.has_status && article.status != spec.status) continue;
        if (article.score < spec.min_score) continue;
        selected.push_back(article);
    }
    sort(selected.begin(), selected.end(), filteredHarder);
    return selected;
}

int relevanceFor(const Article& article, int weight) {
    return 2 * article.score + article.quality + article.freshness +
           (weight * article.score) / 100;
}

vector<Ranked> rankRecommendations(const vector<Article>& articles,
                                   const vector<Pref>& prefs,
                                   const string& user, int limit) {
    unordered_map<string, int> weights;
    for (const Pref& pref : prefs) {
        if (pref.user == user) weights[keyFor(user, pref.topic)] = pref.weight;
    }
    vector<Ranked> ranked;
    for (const Article& article : articles) {
        if (article.status != "live") continue;
        auto found = weights.find(keyFor(user, article.topic));
        if (found == weights.end()) continue;
        Ranked item;
        item.article = article;
        item.relevance = relevanceFor(article, found->second);
        ranked.push_back(item);
    }
    sort(ranked.begin(), ranked.end(), rankedHarder);
    if (static_cast<int>(ranked.size()) > limit) {
        ranked.resize(static_cast<size_t>(limit));
    }
    return ranked;
}

const Article* topArticle(const vector<Article>& articles) {
    if (articles.empty()) return nullptr;
    return &(*min_element(articles.begin(), articles.end(), filteredHarder));
}

pair<string, int> topTopic(const vector<pair<string, int> >& counts) {
    if (counts.empty()) return make_pair(string(), 0);
    pair<string, int> leader = counts[0];
    for (const pair<string, int>& entry : counts) {
        if (entry.second > leader.second ||
            (entry.second == leader.second && entry.first < leader.first)) {
            leader = entry;
        }
    }
    return leader;
}

}
}
