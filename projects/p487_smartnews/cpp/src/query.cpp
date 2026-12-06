#include "app.hpp"

std::string listTopic(const Catalog &catalog, const std::string &topic) {
    if (topic.empty()) {
        return "ERR ARG LIST";
    }
    std::vector<const Article *> matches;
    std::map<std::string, Article>::const_iterator it = catalog.articles.begin();
    while (it != catalog.articles.end()) {
        const Article &article = it->second;
        if (article.topic == topic) {
            matches.push_back(&article);
        }
        ++it;
    }
    if (matches.empty()) {
        return "LIST EMPTY";
    }
    std::string text = "LIST";
    for (size_t i = 0; i < matches.size(); i += 1) {
        const Article *article = matches[i];
        text += " " + article->id + ":" + std::to_string(article->quality) + ":" + std::to_string(article->freshness);
    }
    return text;
}

std::map<std::string, int> countByTopic(const Catalog &catalog) {
    std::map<std::string, int> counts;
    std::map<std::string, Article>::const_iterator it = catalog.articles.begin();
    while (it != catalog.articles.end()) {
        const std::string &topic = it->second.topic;
        std::map<std::string, int>::iterator found = counts.find(topic);
        if (found == counts.end()) {
            counts[topic] = 1;
        } else {
            found->second += 1;
        }
        ++it;
    }
    return counts;
}

std::map<std::string, int> countByAuthor(const Catalog &catalog) {
    std::map<std::string, int> counts;
    std::map<std::string, Article>::const_iterator it = catalog.articles.begin();
    while (it != catalog.articles.end()) {
        const std::string &author = it->second.author;
        if (counts.find(author) == counts.end()) {
            counts[author] = 1;
        } else {
            counts[author] += 1;
        }
        ++it;
    }
    return counts;
}

int distinctUsers(const Catalog &catalog) {
    std::vector<std::string> users;
    std::map<std::pair<std::string, std::string>, Pref>::const_iterator it = catalog.prefs.begin();
    while (it != catalog.prefs.end()) {
        const std::string &user = it->second.user;
        bool seen = false;
        for (size_t i = 0; i < users.size(); i += 1) {
            if (users[i] == user) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            users.push_back(user);
        }
        ++it;
    }
    return static_cast<int>(users.size());
}

int totalReads(const Catalog &catalog) {
    int total = 0;
    std::map<std::string, Article>::const_iterator it = catalog.articles.begin();
    while (it != catalog.articles.end()) {
        total += it->second.reads;
        ++it;
    }
    return total;
}
