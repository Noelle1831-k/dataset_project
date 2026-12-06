#include "app.hpp"

int meanRelevance(const Store &st) {
    long long total = 0;
    map<string, Article>::const_iterator it = st.articles.begin();
    while (it != st.articles.end()) {
        total += relevance(st, it->second);
        ++it;
    }
    if (st.articles.empty()) {
        return 0;
    }
    return static_cast<int>(total / static_cast<long long>(st.articles.size()));
}

int maxRelevance(const Store &st) {
    int best = 0;
    bool first = true;
    map<string, Article>::const_iterator it = st.articles.begin();
    while (it != st.articles.end()) {
        int val = relevance(st, it->second);
        if (first) {
            best = val;
            first = false;
        } else if (val > best) {
            best = val;
        }
        ++it;
    }
    return best;
}

int minRelevance(const Store &st) {
    int best = 0;
    bool first = true;
    map<string, Article>::const_iterator it = st.articles.begin();
    while (it != st.articles.end()) {
        int val = relevance(st, it->second);
        if (first) {
            best = val;
            first = false;
        } else if (val < best) {
            best = val;
        }
        ++it;
    }
    return best;
}

int wordTotal(const Store &st) {
    int total = 0;
    map<string, Article>::const_iterator it = st.articles.begin();
    while (it != st.articles.end()) {
        total += it->second.words;
        ++it;
    }
    return total;
}

vector<pair<string, int>> statsBlock(const Store &st) {
    vector<pair<string, int>> rows;
    rows.push_back(make_pair("total", static_cast<int>(st.articles.size())));
    rows.push_back(make_pair("bookmarked", st.bookmarkCount));
    rows.push_back(make_pair("topics", storeDistinctTopics(st)));
    rows.push_back(make_pair("sources", storeDistinctSources(st)));
    rows.push_back(make_pair("mean_rel", meanRelevance(st)));
    rows.push_back(make_pair("max_rel", maxRelevance(st)));
    return rows;
}

vector<string> formatStats(const Store &st) {
    vector<string> lines;
    vector<pair<string, int>> rows = statsBlock(st);
    for (size_t i = 0; i < rows.size(); i += 1) {
        lines.push_back(rows[i].first + "=" + to_string(rows[i].second));
    }
    return lines;
}

vector<int> bucketCounts(const Store &st) {
    vector<int> buckets(4, 0);
    map<string, Article>::const_iterator it = st.articles.begin();
    while (it != st.articles.end()) {
        int score = it->second.score;
        if (score < 25) {
            buckets[0] += 1;
        } else if (score < 50) {
            buckets[1] += 1;
        } else if (score < 75) {
            buckets[2] += 1;
        } else {
            buckets[3] += 1;
        }
        ++it;
    }
    return buckets;
}
