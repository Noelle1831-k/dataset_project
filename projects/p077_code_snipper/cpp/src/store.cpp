#include "app.hpp"

int snippet_score(const Snippet &snip) {
    int chars = 0;
    for (size_t i = 0; i < snip.body.size(); i += 1) {
        chars += static_cast<int>(snip.body[i].size());
    }
    int total = static_cast<int>(snip.body.size()) * 10;
    total += static_cast<int>(snip.tags.size()) * 4;
    total += chars / 8;
    return total;
}

int store_count(const Store &st) {
    return static_cast<int>(st.order.size());
}

bool store_full(const Store &st) {
    return st.order.size() >= 512;
}

int store_find(const Store &st, const std::string &id) {
    for (size_t i = 0; i < st.items.size(); i += 1) {
        if (st.items[i].id == id) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Snippet *store_get(Store &st, const std::string &id) {
    int pos = store_find(st, id);
    if (pos < 0) {
        return NULL;
    }
    return &st.items[static_cast<size_t>(pos)];
}

void store_put(Store &st, const Snippet &snip) {
    int pos = store_find(st, snip.id);
    if (pos >= 0) {
        st.items[static_cast<size_t>(pos)] = snip;
        return;
    }
    st.items.push_back(snip);
    st.order.push_back(snip.id);
    st.by_lang[snip.lang].push_back(snip.id);
}

bool store_remove(Store &st, const std::string &id) {
    int pos = store_find(st, id);
    if (pos < 0) {
        return false;
    }
    std::string lang = st.items[static_cast<size_t>(pos)].lang;
    st.items.erase(st.items.begin() + pos);
    for (size_t i = 0; i < st.order.size(); i += 1) {
        if (st.order[i] == id) {
            st.order.erase(st.order.begin() + static_cast<int>(i));
            break;
        }
    }
    std::vector<std::string> &bucket = st.by_lang[lang];
    for (size_t i = 0; i < bucket.size(); i += 1) {
        if (bucket[i] == id) {
            bucket.erase(bucket.begin() + static_cast<int>(i));
            break;
        }
    }
    return true;
}

std::vector<std::string> store_ids(const Store &st) {
    return st.order;
}

std::vector<std::string> store_langs(const Store &st) {
    std::vector<std::string> found;
    for (int i = 0; i < LANG_COUNT; i += 1) {
        std::map<std::string, std::vector<std::string> >::const_iterator it;
        it = st.by_lang.find(std::string(LANGS[i]));
        if (it != st.by_lang.end() && !it->second.empty()) {
            found.push_back(std::string(LANGS[i]));
        }
    }
    return found;
}

int store_total_lines(const Store &st) {
    int total = 0;
    for (size_t i = 0; i < st.items.size(); i += 1) {
        total += static_cast<int>(st.items[i].body.size());
    }
    return total;
}

void store_reindex(Store &st, const Snippet &snip, const std::string &old_lang) {
    if (old_lang == snip.lang) {
        return;
    }
    std::vector<std::string> &old_bucket = st.by_lang[old_lang];
    for (size_t i = 0; i < old_bucket.size(); i += 1) {
        if (old_bucket[i] == snip.id) {
            old_bucket.erase(old_bucket.begin() + static_cast<int>(i));
            break;
        }
    }
    st.by_lang[snip.lang].push_back(snip.id);
}
