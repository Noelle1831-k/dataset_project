#include "app.hpp"

void storeInit(Store &st) {
    st.articles.clear();
    st.order.clear();
    st.topicW.clear();
    st.sourceW.clear();
    st.bookmarkCount = 0;
}

bool storeHas(const Store &st, const string &aid) {
    return st.articles.find(aid) != st.articles.end();
}

Article *storeGet(Store &st, const string &aid) {
    map<string, Article>::iterator it = st.articles.find(aid);
    if (it == st.articles.end()) {
        return NULL;
    }
    return &it->second;
}

bool storeInsert(Store &st, const Article &art) {
    if (storeHas(st, art.aid)) {
        return false;
    }
    st.articles[art.aid] = art;
    st.order.push_back(art.aid);
    if (art.bookmarked) {
        st.bookmarkCount += 1;
    }
    return true;
}

bool storeRemove(Store &st, const string &aid, Article &out) {
    map<string, Article>::iterator it = st.articles.find(aid);
    if (it == st.articles.end()) {
        return false;
    }
    out = it->second;
    st.articles.erase(it);
    size_t i = 0;
    while (i < st.order.size()) {
        if (st.order[i] == aid) {
            st.order.erase(st.order.begin() + static_cast<int>(i));
            break;
        }
        i += 1;
    }
    if (out.bookmarked) {
        st.bookmarkCount -= 1;
    }
    return true;
}

vector<string> storeAllIds(const Store &st) {
    vector<string> ids;
    map<string, Article>::const_iterator it = st.articles.begin();
    while (it != st.articles.end()) {
        ids.push_back(it->first);
        ++it;
    }
    return ids;
}

int storeTopicWeight(const Store &st, const string &topic) {
    map<string, int>::const_iterator it = st.topicW.find(topic);
    if (it == st.topicW.end()) {
        return DEFAULT_WEIGHT;
    }
    return it->second;
}

int storeSourceWeight(const Store &st, const string &source) {
    map<string, int>::const_iterator it = st.sourceW.find(source);
    if (it == st.sourceW.end()) {
        return DEFAULT_WEIGHT;
    }
    return it->second;
}

bool storeSetTopicWeight(Store &st, const string &topic, int weight, int &old) {
    bool had = st.topicW.find(topic) != st.topicW.end();
    if (had) {
        old = st.topicW[topic];
    }
    st.topicW[topic] = weight;
    return had;
}

bool storeSetSourceWeight(Store &st, const string &source, int weight, int &old) {
    bool had = st.sourceW.find(source) != st.sourceW.end();
    if (had) {
        old = st.sourceW[source];
    }
    st.sourceW[source] = weight;
    return had;
}

bool storeDropTopicWeight(Store &st, const string &topic, int &old) {
    map<string, int>::iterator it = st.topicW.find(topic);
    if (it == st.topicW.end()) {
        return false;
    }
    old = it->second;
    st.topicW.erase(it);
    return true;
}

bool storeDropSourceWeight(Store &st, const string &source, int &old) {
    map<string, int>::iterator it = st.sourceW.find(source);
    if (it == st.sourceW.end()) {
        return false;
    }
    old = it->second;
    st.sourceW.erase(it);
    return true;
}

int storeDistinctTopics(const Store &st) {
    set<string> seen;
    map<string, Article>::const_iterator it = st.articles.begin();
    while (it != st.articles.end()) {
        seen.insert(it->second.topic);
        ++it;
    }
    return static_cast<int>(seen.size());
}

int storeDistinctSources(const Store &st) {
    set<string> seen;
    map<string, Article>::const_iterator it = st.articles.begin();
    while (it != st.articles.end()) {
        seen.insert(it->second.source);
        ++it;
    }
    return static_cast<int>(seen.size());
}
