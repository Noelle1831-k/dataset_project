#include "app.hpp"

#include <algorithm>

int effectiveTopicWeight(const Store &st, const Article &art) {
    int tw = storeTopicWeight(st, art.topic);
    if (st.sourceW.find(art.source) != st.sourceW.end()) {
        int sw = storeSourceWeight(st, art.source);
        return (tw * 3 + sw) / 4;
    }
    return tw;
}

int relevance(const Store &st, const Article &art) {
    int tw = effectiveTopicWeight(st, art);
    int words = art.words;
    if (words > WORD_CAP) {
        words = WORD_CAP;
    }
    int baseTerm = art.score * tw * 2;
    int wordTerm = words * WORD_STEP;
    int markTerm = art.bookmarked ? BOOKMARK_BONUS : 0;
    int total = baseTerm + wordTerm + markTerm;
    return total / SCORE_SHIFT;
}

bool rankLess(const Store &st, const Article &left, const Article &right) {
    int lr = relevance(st, left);
    int rr = relevance(st, right);
    if (lr != rr) {
        return lr > rr;
    }
    if (left.words != right.words) {
        return left.words > right.words;
    }
    return left.aid < right.aid;
}

vector<Article> topK(const Store &st, int k) {
    vector<Article> pool;
    map<string, Article>::const_iterator it = st.articles.begin();
    while (it != st.articles.end()) {
        pool.push_back(it->second);
        ++it;
    }
    sort(pool.begin(), pool.end(), [&st](const Article &a, const Article &b) {
        return rankLess(st, a, b);
    });
    if (k < static_cast<int>(pool.size())) {
        pool.resize(static_cast<size_t>(k));
    }
    return pool;
}

int relOf(const Store &st, const string &aid) {
    map<string, Article>::const_iterator it = st.articles.find(aid);
    if (it == st.articles.end()) {
        return -1;
    }
    return relevance(st, it->second);
}
