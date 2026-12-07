#ifndef SMARTNEWS_COMMON_HPP
#define SMARTNEWS_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Duplicate, Range, Empty, Syntax };

struct Line {
    std::string command;
    std::unordered_map<std::string, std::string> fields;
};

struct Article {
    std::string id;
    std::string topic;
    std::string source;
    int score = 0;
    int quality = 0;
    int freshness = 0;
    std::string status = "live";
};

struct Pref {
    std::string user;
    std::string topic;
    int weight = 0;
};

struct FilterSpec {
    std::string topic;
    std::string source;
    std::string status;
    bool has_topic = false;
    bool has_source = false;
    bool has_status = false;
    int min_score = 0;
};

struct Ranked {
    Article article;
    int relevance = 0;
};

struct Response {
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

struct Registry {
    std::unordered_map<std::string, Article> articles;
    std::unordered_map<std::string, Pref> prefs;

    int articleCount() const;
    int prefCount() const;
    int userCount() const;
    Status add(const Article& article);
    const Article* find(const std::string& id) const;
    Status replace(const Article& article);
    Status remove(const std::string& id);
    void setPref(const Pref& pref);
    int prefWeight(const std::string& user, const std::string& topic) const;
    bool hasUser(const std::string& user) const;
    std::vector<Article> listArticles() const;
    std::vector<Pref> listPrefs() const;
    std::vector<std::pair<std::string, int> > topicCounts() const;
};

struct JournalLog {
    std::deque<Registry> snapshots;
    static const std::size_t CAPACITY = 64;

    void capture(const Registry& registry);
    int size() const;
    Status rollback(int amount, Registry& state, int& restored);
};

class OperationEngine {
public:
    Response dispatch(const Line& line);
private:
    Response registerArticle(const Line& line);
    Response updateArticle(const Line& line);
    Response removeArticle(const Line& line);
    Response setPref(const Line& line);
    Response recommend(const Line& line);
    Response filter(const Line& line);
    Response inspect(const Line& line);
    Response report(const Line& line);
    Response rollback(const Line& line);
    Registry registry_;
    JournalLog journal_;
};

namespace lex {
Status parseLine(const std::string& raw, Line& line, bool& empty);
Status checkKeys(const Line& line, std::initializer_list<const char*> allowed,
                 std::initializer_list<const char*> required);
Status readInt(const Line& line, const std::string& key, i64& value,
               i64 minimum, i64 maximum, bool required = true, i64 fallback = 0);
Status readWord(const Line& line, const std::string& key, std::string& value,
                std::size_t maximum = 24, bool required = true);
}

namespace dom {
Status buildArticle(const Line& line, Article& article);
Status patchArticle(const Article& base, const Line& line, Article& article);
Status buildPref(const Line& line, Pref& pref);
Status parseStatus(const std::string& text, std::string& status);
Status parseLimit(const Line& line, int& limit);
}

namespace srch {
std::vector<Article> filterArticles(const std::vector<Article>& articles,
                                   const FilterSpec& spec);
int relevanceFor(const Article& article, int weight);
std::vector<Ranked> rankRecommendations(const std::vector<Article>& articles,
                                        const std::vector<Pref>& prefs,
                                        const std::string& user, int limit);
const Article* topArticle(const std::vector<Article>& articles);
std::pair<std::string, int> topTopic(
    const std::vector<std::pair<std::string, int> >& counts);
}

namespace met {
std::string formatArticle(const Article& article);
std::vector<std::string> reportLines(const Registry& registry);
}

std::string statusCode(Status status);

}

#endif
