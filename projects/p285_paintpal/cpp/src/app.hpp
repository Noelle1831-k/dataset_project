#ifndef PAINTPAL_APP_HPP
#define PAINTPAL_APP_HPP

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace paintpal {

struct Item {
    std::string id;
    int layer;
    int x;
    int y;
    int w;
    int h;
    std::string color;
    std::string brush;
    int size;
    int opacity;
    std::string blend;
};

struct Action {
    std::string kind;
    std::string id;
    bool has_previous;
    Item previous;
};

struct Store {
    int width;
    int height;
    bool ready;
    std::vector<Item> items;
    std::vector<Action> history;
};

namespace parser {
std::vector<std::string> tokenize(const std::string &line);
bool parse_uint(const std::string &token, int &value);
bool valid_id(const std::string &token);
bool valid_color(const std::string &token);
bool int_in(const std::string &token, int low, int high, int &value, std::string &err);
bool parse_stroke(const std::vector<std::string> &args, Item &item, std::string &err);
bool parse_modify(const std::vector<std::string> &args, std::string &ident,
                  std::string &field, std::string &value, std::string &err);
bool parse_filter_layer(const std::string &token, int &layer, std::string &err);
bool parse_filter_blend(const std::string &token, std::string &blend, std::string &err);
}

namespace store {
void new_store(Store &state);
void reset_canvas(Store &state, int width, int height);
Item *find_item(Store &state, const std::string &ident);
bool insert_item(Store &state, const Item &item);
void replace_item(Store &state, const Item &item);
bool remove_item(Store &state, const std::string &ident);
std::vector<std::string> sorted_ids(const Store &state);
std::vector<const Item *> all_items(const Store &state);
long long clipped_area(const Store &state, const Item &item);
long long stroke_weight(const Store &state, const Item &item);
}

namespace history {
void record(Store &state, const std::string &kind, const std::string &ident,
            const Item *previous);
std::vector<std::string> undo(Store &state);
}

namespace mutations {
std::vector<std::string> add_stroke(Store &state, const std::vector<std::string> &args);
std::vector<std::string> modify_stroke(Store &state, const std::vector<std::string> &args);
std::vector<std::string> delete_stroke(Store &state, const std::vector<std::string> &args);
}

namespace ranking {
long long metric_value(const Store &state, const Item &item, const std::string &metric);
std::vector<std::pair<long long, std::string>> ranked_items(
    const Store &state, const std::string &metric, int layer);
std::vector<std::pair<long long, std::string>> top_items(
    const Store &state, const std::string &metric, int k, int layer);
std::vector<std::string> handle_top(Store &state, const std::vector<std::string> &args);
}

namespace query {
std::string item_row(const Item &item);
std::vector<std::string> query_list(Store &state, const std::vector<std::string> &args);
std::vector<std::string> handle_query(Store &state, const std::vector<std::string> &args);
}

namespace analytics {
std::vector<std::string> compute_stats(const Store &state);
}

}

#endif
