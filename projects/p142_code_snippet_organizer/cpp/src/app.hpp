#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>

namespace app {

struct Snippet {
    std::string sid;
    std::string lang;
    int size;
    int score;
    int uses;
    std::vector<std::string> tags;
};

struct Store {
    std::vector<Snippet> items;

    int count() const;
    Snippet *find(const std::string &sid);
    void insert(const Snippet &item);
    bool erase(const std::string &sid);
    std::vector<Snippet> snapshot() const;
    void restore(const std::vector<Snippet> &state);
    int unique_languages() const;
    int unique_tags() const;
};

struct Frame {
    std::string action;
    std::vector<Snippet> state;
};

struct History {
    std::vector<Frame> frames;

    void record(Store &store, const std::string &action);
    std::string undo(Store &store);
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_uint(const std::string &token, int upper, int &out);
bool valid_id(const std::string &value);
bool valid_lang(const std::string &value);
bool valid_tag(const std::string &value);
bool parse_tags(const std::string &token, std::vector<std::string> &out);
bool parse_size(const std::string &token, int &out);
bool parse_score(const std::string &token, int &out);
bool parse_bound(const std::string &token, int &out);
bool parse_k(const std::string &token, int &out);
std::string tag_csv(const std::vector<std::string> &tags);

std::vector<std::string> add_item(Store &store, History &history,
    const std::string &sid, const std::string &lang, int size, int score,
    const std::vector<std::string> &tags);
std::vector<std::string> modify_item(Store &store, History &history,
    const std::string &sid, int size, int score,
    const std::vector<std::string> &tags);
std::vector<std::string> use_item(Store &store, History &history,
    const std::string &sid);
std::vector<std::string> drop_item(Store &store, History &history,
    const std::string &sid);

bool matches(const Snippet &item, const std::string &lang,
    const std::string &tag, int low, int high);
std::vector<Snippet> search_items(Store &store, const std::string &lang,
    const std::string &tag, int low, int high);
std::vector<std::string> format_search(const std::vector<Snippet> &rows);

int relevance(const Snippet &item);
std::vector<Snippet> rank_items(Store &store, const std::string &tag,
    int limit);
std::vector<std::string> format_rank(const std::vector<Snippet> &rows);

int median_size(std::vector<int> sizes);
std::vector<int> catalog_stats(Store &store);
std::string format_stats(const std::vector<int> &values);

std::vector<std::string> handle_find(Store &store,
    const std::vector<std::string> &tokens);
std::vector<std::string> dispatch(Store &store, History &history,
    const std::vector<std::string> &tokens);
int run();

}

#endif
