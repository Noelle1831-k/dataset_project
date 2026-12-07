#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <string>
#include <vector>

const int MAX_SNIPPETS = 64;
const int MAX_HISTORY = 64;
const int MAX_DESC_LEN = 200;
const int MAX_ID_LEN = 12;
const int MAX_TAG_LEN = 10;
const int MAX_LANG_LEN = 6;
const int INT_LIMIT = 1000000000;

struct Item {
    std::string id;
    std::string tag;
    std::string lang;
    int chars;
    int score;
    std::string desc;
};

struct Store {
    std::vector<std::string> order;
    std::vector<Item> items;
    long long seq;
};

struct HistEntry {
    std::string op;
    std::string id;
    bool has_before;
    Item before;
};

using Rows = std::vector<std::string>;
using Args = std::vector<std::string>;
using History = std::vector<HistEntry>;

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, int &out);
bool valid_id(const std::string &text);
bool valid_tag(const std::string &text);
bool valid_lang(const std::string &text);
bool valid_text(const std::string &text, int max_len);
bool in_range(int value, int low, int high);

Store make_store();
Item make_item(const std::string &sid, const std::string &tag, const std::string &lang,
               int chars, int score, const std::string &desc);
int snippet_count(Store &st);
int find_index(Store &st, const std::string &sid);
Item *get_item(Store &st, const std::string &sid);
bool is_full(Store &st);
void put_item(Store &st, const Item &item);
bool drop_item(Store &st, const std::string &sid);
std::vector<Item> list_items(Store &st, const std::string &tag);

Rows op_add(Store &st, History &hist, const Args &args);
Rows op_upd(Store &st, History &hist, const Args &args);
Rows op_retag(Store &st, History &hist, const Args &args);
Rows op_del(Store &st, History &hist, const Args &args);

void hist_record(History &hist, const std::string &op, const std::string &sid, const Item *before);
Rows op_undo(Store &st, History &hist);

Rows op_get(Store &st, const Args &args);
std::vector<Item> collect_tag(Store &st, const std::string &tag);
Rows op_search(Store &st, const Args &args);

bool ranks_before(const Item &left, const Item &right);
std::vector<Item> sort_items(const std::vector<Item> &items);
Rows op_top(Store &st, const Args &args);

Rows op_stats(Store &st, const Args &args);
std::vector<std::string> wrap_words(const std::string &desc, int width);
Rows op_wrap(Store &st, const Args &args);

#endif
