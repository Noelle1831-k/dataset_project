#include "common.hpp"

#include <unordered_set>

using namespace std;
using namespace engine;

namespace {

string prefKey(const string& user, const string& topic) {
    return user + "\x1f" + topic;
}

bool articleOrder(const Article& left, const Article& right) {
    return left.id < right.id;
}

bool prefOrder(const Pref& left, const Pref& right) {
    if (left.user != right.user) return left.user < right.user;
    return left.topic < right.topic;
}

}

namespace engine {

int Registry::articleCount() const {
    return static_cast<int>(articles.size());
}

int Registry::prefCount() const {
    return static_cast<int>(prefs.size());
}

int Registry::userCount() const {
    unordered_set<string> users;
    for (const auto& entry : prefs) users.insert(entry.second.user);
    return static_cast<int>(users.size());
}

Status Registry::add(const Article& article) {
    if (articles.count(article.id) != 0U) return Status::Duplicate;
    articles[article.id] = article;
    return Status::Ok;
}

const Article* Registry::find(const string& id) const {
    auto found = articles.find(id);
    return found == articles.end() ? nullptr : &found->second;
}

Status Registry::replace(const Article& article) {
    if (articles.count(article.id) == 0U) return Status::NotFound;
    articles[article.id] = article;
    return Status::Ok;
}

Status Registry::remove(const string& id) {
    if (articles.count(id) == 0U) return Status::NotFound;
    articles.erase(id);
    return Status::Ok;
}

void Registry::setPref(const Pref& pref) {
    prefs[prefKey(pref.user, pref.topic)] = pref;
}

int Registry::prefWeight(const string& user, const string& topic) const {
    auto found = prefs.find(prefKey(user, topic));
    return found == prefs.end() ? 0 : found->second.weight;
}

bool Registry::hasUser(const string& user) const {
    for (const auto& entry : prefs) {
        if (entry.second.user == user) return true;
    }
    return false;
}

vector<Article> Registry::listArticles() const {
    vector<Article> result;
    for (const auto& entry : articles) result.push_back(entry.second);
    sort(result.begin(), result.end(), articleOrder);
    return result;
}

vector<Pref> Registry::listPrefs() const {
    vector<Pref> result;
    for (const auto& entry : prefs) result.push_back(entry.second);
    sort(result.begin(), result.end(), prefOrder);
    return result;
}

vector<pair<string, int> > Registry::topicCounts() const {
    unordered_map<string, int> counts;
    for (const auto& entry : articles) {
        counts[entry.second.topic] += 1;
    }
    vector<pair<string, int> > result(counts.begin(), counts.end());
    return result;
}

}
