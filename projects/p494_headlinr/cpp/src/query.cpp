#include "app.hpp"

#include <algorithm>

Article *findById(Store &st, const string &aid) {
    if (!storeHas(st, aid)) {
        return NULL;
    }
    return storeGet(st, aid);
}

vector<string> filterIds(Store &st, const string *topic, const string *source) {
    vector<string> hits;
    vector<string> ids = storeAllIds(st);
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Article &art = st.articles[ids[i]];
        if (topic != NULL && art.topic != *topic) {
            continue;
        }
        if (source != NULL && art.source != *source) {
            continue;
        }
        hits.push_back(ids[i]);
    }
    return hits;
}

vector<string> scanRange(Store &st, int lowWords, int highWords) {
    vector<string> hits;
    map<string, Article>::const_iterator it = st.articles.begin();
    while (it != st.articles.end()) {
        const Article &art = it->second;
        if (art.words < lowWords) {
            ++it;
            continue;
        }
        if (art.words > highWords) {
            ++it;
            continue;
        }
        hits.push_back(art.aid);
        ++it;
    }
    sort(hits.begin(), hits.end());
    return hits;
}

vector<Row> listRows(Store &st, const string *topic, const string *source) {
    vector<Row> rows;
    vector<string> ids = filterIds(st, topic, source);
    for (size_t i = 0; i < ids.size(); i += 1) {
        Row row;
        row.id = ids[i];
        row.rel = relevance(st, st.articles[ids[i]]);
        rows.push_back(row);
    }
    return rows;
}

vector<string> searchTopicPrefix(Store &st, const string &prefix) {
    vector<string> hits;
    vector<string> ids = storeAllIds(st);
    for (size_t i = 0; i < ids.size(); i += 1) {
        const Article &art = st.articles[ids[i]];
        if (art.topic.compare(0, prefix.size(), prefix) == 0) {
            hits.push_back(ids[i]);
        }
    }
    return hits;
}

vector<string> detailLines(Store &st, const Article &art) {
    vector<string> lines;
    lines.push_back("id=" + art.aid);
    lines.push_back("topic=" + art.topic);
    lines.push_back("source=" + art.source);
    lines.push_back("score=" + to_string(art.score));
    lines.push_back("words=" + to_string(art.words));
    lines.push_back("book=" + to_string(art.bookmarked));
    lines.push_back("rel=" + to_string(relevance(st, art)));
    return lines;
}

int countBookmarked(const Store &st) {
    int total = 0;
    map<string, Article>::const_iterator it = st.articles.begin();
    while (it != st.articles.end()) {
        if (it->second.bookmarked) {
            total += 1;
        }
        ++it;
    }
    return total;
}
