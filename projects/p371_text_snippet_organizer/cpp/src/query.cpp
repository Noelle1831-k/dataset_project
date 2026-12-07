#include "app.hpp"

using namespace std;

Rows op_get(Store &st, const Args &args) {
    if (args.size() != 1) {
        return Rows{"ERR SYNTAX"};
    }
    if (!valid_id(args[0])) {
        return Rows{"ERR ARG"};
    }
    Item *item = get_item(st, args[0]);
    if (item == nullptr) {
        return Rows{"ERR NOTFOUND"};
    }
    string line = "GET " + item->id + " " + item->tag + " " + item->lang + " " +
                  to_string(item->chars) + " " + to_string(item->score) + " " + item->desc;
    return Rows{line};
}

vector<Item> collect_tag(Store &st, const string &tag) {
    if (tag != "*" && !valid_tag(tag)) {
        return vector<Item>();
    }
    return list_items(st, tag);
}

Rows op_search(Store &st, const Args &args) {
    if (args.empty()) {
        return Rows{"ERR SYNTAX"};
    }
    string text;
    for (size_t i = 0; i < args.size(); i++) {
        if (i > 0) {
            text.push_back(' ');
        }
        text += args[i];
    }
    if (!valid_text(text, MAX_DESC_LEN)) {
        return Rows{"ERR ARG"};
    }
    vector<Item> hits;
    for (size_t i = 0; i < st.order.size(); i++) {
        Item &item = st.items[i];
        if (item.desc.find(text) != string::npos) {
            hits.push_back(item);
        }
    }
    vector<Item> ordered = sort_items(hits);
    Rows rows;
    rows.push_back("SEARCH " + to_string(ordered.size()));
    for (size_t i = 0; i < ordered.size(); i++) {
        Item &item = ordered[i];
        rows.push_back("S" + to_string(i + 1) + " " + item.id + " " +
                       to_string(item.score) + " " + to_string(item.chars));
    }
    return rows;
}
