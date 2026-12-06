#include "app.hpp"

Catalog makeCatalog() {
    Catalog catalog;
    catalog.nowMs = 0;
    return catalog;
}

Article *lookupArticle(Catalog &catalog, const std::string &id) {
    std::map<std::string, Article>::iterator it = catalog.articles.find(id);
    if (it == catalog.articles.end()) {
        return nullptr;
    }
    return &it->second;
}

const Article *lookupArticle(const Catalog &catalog, const std::string &id) {
    std::map<std::string, Article>::const_iterator it = catalog.articles.find(id);
    if (it == catalog.articles.end()) {
        return nullptr;
    }
    return &it->second;
}

Pref *lookupPref(Catalog &catalog, const std::string &user, const std::string &topic) {
    std::pair<std::string, std::string> key(user, topic);
    std::map<std::pair<std::string, std::string>, Pref>::iterator it = catalog.prefs.find(key);
    if (it == catalog.prefs.end()) {
        return nullptr;
    }
    return &it->second;
}

int prefWeight(const Catalog &catalog, const std::string &user, const std::string &topic) {
    std::pair<std::string, std::string> key(user, topic);
    std::map<std::pair<std::string, std::string>, Pref>::const_iterator it = catalog.prefs.find(key);
    if (it == catalog.prefs.end()) {
        return DEFAULT_WEIGHT;
    }
    return it->second.weight;
}

int articleCount(const Catalog &catalog) {
    return static_cast<int>(catalog.articles.size());
}

int prefCount(const Catalog &catalog) {
    return static_cast<int>(catalog.prefs.size());
}
