#include "app.hpp"

std::string cmdAdd(Catalog &catalog, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR ARGS ADD";
    }
    const std::string &aid = args[0];
    const std::string &topic = args[1];
    const std::string &qualityText = args[2];
    const std::string &freshText = args[3];
    const std::string &author = args[4];
    if (!isIdentifier(aid) || !isIdentifier(topic)) {
        return "ERR ARG ADD";
    }
    if (!isIdentifier(author)) {
        return "ERR ARG ADD";
    }
    long long qualityRaw = 0;
    if (!parseInteger(qualityText, qualityRaw)) {
        return "ERR ARG ADD";
    }
    if (qualityRaw < 0 || qualityRaw > 10000) {
        return "ERR RANGE quality";
    }
    long long freshRaw = 0;
    if (!parseInteger(freshText, freshRaw)) {
        return "ERR ARG ADD";
    }
    if (freshRaw < 0 || freshRaw > 10000) {
        return "ERR RANGE freshness";
    }
    if (lookupArticle(catalog, aid) != nullptr) {
        return "ERR DUP " + aid;
    }
    if (articleCount(catalog) >= MAX_ARTICLES) {
        return "ERR CAP articles";
    }
    Article article;
    article.id = aid;
    article.topic = topic;
    article.author = author;
    article.quality = static_cast<int>(qualityRaw);
    article.freshness = static_cast<int>(freshRaw);
    article.reads = 0;
    catalog.articles[aid] = article;
    return "OK ADD " + aid;
}

std::string cmdDel(Catalog &catalog, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS DEL";
    }
    const std::string &aid = args[0];
    if (!isIdentifier(aid)) {
        return "ERR ARG DEL";
    }
    if (lookupArticle(catalog, aid) == nullptr) {
        return "ERR NOENT " + aid;
    }
    catalog.articles.erase(aid);
    return "OK DEL " + aid;
}

std::string cmdPref(Catalog &catalog, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARGS PREF";
    }
    const std::string &user = args[0];
    const std::string &topic = args[1];
    long long weightRaw = 0;
    if (!isIdentifier(user) || !isIdentifier(topic)) {
        return "ERR ARG PREF";
    }
    if (!parseInteger(args[2], weightRaw)) {
        return "ERR ARG PREF";
    }
    if (weightRaw < 0 || weightRaw > 10000) {
        return "ERR RANGE weight";
    }
    if (lookupPref(catalog, user, topic) == nullptr && prefCount(catalog) >= MAX_PREFS) {
        return "ERR CAP prefs";
    }
    Pref entry;
    entry.user = user;
    entry.topic = topic;
    entry.weight = static_cast<int>(weightRaw);
    std::pair<std::string, std::string> key(user, topic);
    catalog.prefs[key] = entry;
    return "OK PREF " + user + " " + topic + " " + std::to_string(entry.weight);
}

std::string cmdTouch(Catalog &catalog, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS TOUCH";
    }
    const std::string &aid = args[0];
    if (!isIdentifier(aid)) {
        return "ERR ARG TOUCH";
    }
    Article *article = lookupArticle(catalog, aid);
    if (article == nullptr) {
        return "ERR NOENT " + aid;
    }
    article->reads += 1;
    int fresh = article->freshness + 250;
    if (fresh > FRESH_CAP) {
        fresh = FRESH_CAP;
    }
    article->freshness = fresh;
    return "OK TOUCH " + aid + " reads=" + std::to_string(article->reads) + " fresh=" + std::to_string(fresh);
}

std::string cmdTick(Catalog &catalog, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS TICK";
    }
    long long delta = 0;
    if (!parseInteger(args[0], delta)) {
        return "ERR ARG TICK";
    }
    if (delta < 0 || delta > INT_MAX_VALUE) {
        return "ERR RANGE delta";
    }
    long long drop = delta / 100;
    std::map<std::string, Article>::iterator it = catalog.articles.begin();
    while (it != catalog.articles.end()) {
        Article &article = it->second;
        if (drop >= article.freshness) {
            article.freshness = 0;
        } else {
            article.freshness -= static_cast<int>(drop);
        }
        ++it;
    }
    catalog.nowMs += delta;
    return "OK TICK now=" + std::to_string(catalog.nowMs) + " articles=" + std::to_string(articleCount(catalog));
}
