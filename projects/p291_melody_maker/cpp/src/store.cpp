#include "app.hpp"

const Style STYLES[5] = {
    {"RAW", 60, 0xFFFu},
    {"POP", 120, (1u << 0) | (1u << 2) | (1u << 4) | (1u << 5) | (1u << 7) | (1u << 9) | (1u << 11)},
    {"JAZZ", 96, (1u << 0) | (1u << 3) | (1u << 5) | (1u << 6) | (1u << 7) | (1u << 10)},
    {"FOLK", 100, (1u << 0) | (1u << 2) | (1u << 4) | (1u << 7) | (1u << 9)},
    {"CLASSICAL", 88, (1u << 0) | (1u << 2) | (1u << 3) | (1u << 5) | (1u << 7) | (1u << 8) | (1u << 11)},
};

const int STYLE_COUNT = 5;

void store_init(Store &st)
{
    st.events.clear();
    st.style_idx = 0;
}

int store_find(const Store &st, const std::string &sid)
{
    for (size_t i = 0; i < st.events.size(); ++i) {
        if (st.events[i].id == sid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

Note *store_get(Store &st, const std::string &sid)
{
    int idx = store_find(st, sid);
    if (idx < 0) {
        return NULL;
    }
    return &st.events[static_cast<size_t>(idx)];
}

int store_append(Store &st, const Note &note)
{
    if (static_cast<int>(st.events.size()) >= MAX_EVENTS) {
        return -1;
    }
    st.events.push_back(note);
    return static_cast<int>(st.events.size()) - 1;
}

int store_insert(Store &st, int pos, const Note &note)
{
    if (static_cast<int>(st.events.size()) >= MAX_EVENTS) {
        return -1;
    }
    int at = pos;
    if (at < 0) {
        at = 0;
    }
    if (at > static_cast<int>(st.events.size())) {
        at = static_cast<int>(st.events.size());
    }
    st.events.insert(st.events.begin() + at, note);
    return at;
}

bool store_remove(Store &st, int pos)
{
    if (pos < 0 || pos >= static_cast<int>(st.events.size())) {
        return false;
    }
    st.events.erase(st.events.begin() + pos);
    return true;
}

int style_index(const std::string &name)
{
    for (int i = 0; i < STYLE_COUNT; ++i) {
        if (name == STYLES[i].name) {
            return i;
        }
    }
    return -1;
}

const char *style_name(const Store &st)
{
    return STYLES[st.style_idx].name;
}

int style_tempo(const Store &st)
{
    return STYLES[st.style_idx].tempo;
}

unsigned style_mask(const Store &st)
{
    return STYLES[st.style_idx].mask;
}
