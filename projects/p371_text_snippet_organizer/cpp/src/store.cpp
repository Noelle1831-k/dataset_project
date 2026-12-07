#include "app.hpp"

using namespace std;

Store make_store() {
    Store st;
    st.seq = 0;
    return st;
}

Item make_item(const string &sid, const string &tag, const string &lang,
               int chars, int score, const string &desc) {
    Item item;
    item.id = sid;
    item.tag = tag;
    item.lang = lang;
    item.chars = chars;
    item.score = score;
    item.desc = desc;
    return item;
}

int snippet_count(Store &st) {
    return static_cast<int>(st.order.size());
}

int find_index(Store &st, const string &sid) {
    for (size_t i = 0; i < st.order.size(); i++) {
        if (st.order[i] == sid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Item *get_item(Store &st, const string &sid) {
    int idx = find_index(st, sid);
    if (idx < 0) {
        return nullptr;
    }
    return &st.items[static_cast<size_t>(idx)];
}

bool is_full(Store &st) {
    return static_cast<int>(st.order.size()) >= MAX_SNIPPETS;
}

void put_item(Store &st, const Item &item) {
    int idx = find_index(st, item.id);
    if (idx < 0) {
        st.order.push_back(item.id);
        st.items.push_back(item);
    } else {
        st.items[static_cast<size_t>(idx)] = item;
    }
    st.seq += 1;
}

bool drop_item(Store &st, const string &sid) {
    int idx = find_index(st, sid);
    if (idx < 0) {
        return false;
    }
    st.order.erase(st.order.begin() + idx);
    st.items.erase(st.items.begin() + idx);
    return true;
}

vector<Item> list_items(Store &st, const string &tag) {
    vector<Item> out;
    for (size_t i = 0; i < st.order.size(); i++) {
        Item &item = st.items[i];
        if (tag == "*" || item.tag == tag) {
            out.push_back(item);
        }
    }
    return out;
}
