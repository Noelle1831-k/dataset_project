#include "app.hpp"

int scoreOf(const Article &article, int prefBp) {
    long long base = static_cast<long long>(article.quality) * QUALITY_WEIGHT;
    base += static_cast<long long>(article.freshness) * FRESH_WEIGHT;
    base += static_cast<long long>(prefBp) * PREF_WEIGHT;
    return static_cast<int>(base / SCORE_DIVISOR);
}

bool betterRank(const Candidate &left, const Candidate &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    if (left.article->quality != right.article->quality) {
        return left.article->quality > right.article->quality;
    }
    if (left.article->freshness != right.article->freshness) {
        return left.article->freshness > right.article->freshness;
    }
    return left.article->id < right.article->id;
}

static void insertRanked(std::vector<Candidate> &chosen, const Candidate &candidate, int limit) {
    size_t pos = 0;
    while (pos < chosen.size()) {
        if (betterRank(candidate, chosen[pos])) {
            break;
        }
        pos += 1;
    }
    if (static_cast<int>(pos) >= limit) {
        return;
    }
    std::vector<Candidate>::iterator where = chosen.begin();
    for (size_t i = 0; i < pos; i += 1) {
        ++where;
    }
    chosen.insert(where, candidate);
    if (static_cast<int>(chosen.size()) > limit) {
        chosen.pop_back();
    }
}

std::string recommend(const Catalog &catalog, const std::string &user, int limit) {
    std::vector<Candidate> chosen;
    std::map<std::string, Article>::const_iterator it = catalog.articles.begin();
    while (it != catalog.articles.end()) {
        const Article &article = it->second;
        int prefBp = prefWeight(catalog, user, article.topic);
        Candidate candidate;
        candidate.article = &article;
        candidate.score = scoreOf(article, prefBp);
        insertRanked(chosen, candidate, limit);
        ++it;
    }
    if (chosen.empty()) {
        return "REC NONE";
    }
    std::string text = "REC";
    for (size_t i = 0; i < chosen.size(); i += 1) {
        text += " " + chosen[i].article->id + ":" + std::to_string(chosen[i].score);
    }
    return text;
}
