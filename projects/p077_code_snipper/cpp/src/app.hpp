#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

struct Snippet {
    std::string id;
    std::string lang;
    std::vector<std::string> tags;
    std::vector<std::string> body;
    std::string title;
    int revs;
};

struct Store {
    std::vector<Snippet> items;
    std::vector<std::string> order;
    std::map<std::string, std::vector<std::string> > by_lang;
};

struct UndoEntry {
    std::string kind;
    std::string id;
    bool has_before;
    Snippet before;
};

struct History {
    std::vector<UndoEntry> entries;
};

struct ListRow {
    std::string id;
    std::string lang;
    int lines;
    std::string tags;
    std::string title;
};

struct SearchRow {
    std::string id;
    std::string lang;
    std::string title;
};

struct RankRow {
    int pos;
    std::string id;
    int value;
};

extern const char *LANGS[];
extern const int LANG_COUNT;

std::vector<std::string> tokenize(const std::string &line);
void take_fields(const std::string &line, int count,
                 std::vector<std::string> &head, std::string &rest);
bool parse_int(const std::string &text, int low, int high, int &out);
bool valid_id(const std::string &text);
bool valid_lang(const std::string &text);
bool parse_tags(const std::string &text, std::vector<std::string> &out);
bool valid_title(const std::string &text);
std::string render_title(const std::string &text);
bool decode_body(const std::string &text, std::vector<std::string> &out);

int store_count(const Store &st);
bool store_full(const Store &st);
int store_find(const Store &st, const std::string &id);
Snippet *store_get(Store &st, const std::string &id);
void store_put(Store &st, const Snippet &snip);
bool store_remove(Store &st, const std::string &id);
std::vector<std::string> store_ids(const Store &st);
std::vector<std::string> store_langs(const Store &st);
int store_total_lines(const Store &st);
void store_reindex(Store &st, const Snippet &snip, const std::string &old_lang);
int snippet_score(const Snippet &snip);

bool mut_add(Store &st, History &hist, const std::string &id,
             const std::string &lang, const std::string &tags_text,
             const std::string &title, const std::string &body_text,
             int &lines_out, std::string &err);
bool mut_update(Store &st, History &hist, const std::string &id,
                const std::string &field, const std::string &value,
                std::string &err);
bool mut_delete(Store &st, History &hist, const std::string &id,
                std::string &err);

void history_record_add(History &hist, const std::string &id);
void history_record_update(History &hist, const std::string &id,
                           const Snippet &before);
void history_record_delete(History &hist, const std::string &id,
                           const Snippet &before);
int history_size(const History &hist);
int history_undo(History &hist, Store &st, int count);

std::vector<ListRow> query_list(Store &st, const std::string &lang);
std::vector<SearchRow> query_search(Store &st, const std::string &term);
std::vector<std::string> format_body(const Snippet &snip, int width,
                                     const std::string &mode);
std::string expand_tabs(const std::string &line);
std::vector<std::string> wrap_line(const std::string &line, int width);
std::string highlight_line(const std::string &line, const std::string &lang);
bool is_keyword(const std::string &lang, const std::string &word);

int metric_value(const Snippet &snip, const std::string &by);
std::vector<RankRow> rank_rows(Store &st, int k, const std::string &by);
std::map<std::string, int> leaderboard_positions(Store &st, const std::string &by);

int median_of(std::vector<int> values);
std::vector<std::string> collect_tags(Store &st);
std::vector<std::pair<std::string, int> > stats_rows(Store &st);
std::vector<std::string> report_lines(Store &st);

std::vector<std::string> dispatch_line(Store &st, History &hist,
                                       const std::string &line);

#endif
