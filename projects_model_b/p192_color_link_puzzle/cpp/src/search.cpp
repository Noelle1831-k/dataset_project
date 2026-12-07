#include "common.hpp"

using namespace std;
using namespace engine;

vector<Link> engine::search_filter(const vector<Link> &links, int color, int min_size) {
    vector<Link> selected;
    for (const Link &link : links) {
        if (color >= 0 && link.color != color) continue;
        if (min_size >= 0 && link.size < min_size) continue;
        selected.push_back(link);
    }
    return selected;
}

vector<Link> engine::search_select(const vector<Link> &links, const string &mode, int limit) {
    vector<Link> selected = links;
    if (mode == "score") {
        sort(selected.begin(), selected.end(), [](const Link &a, const Link &b) {
            if (a.score != b.score) return a.score > b.score;
            if (a.size != b.size) return a.size > b.size;
            return a.seq < b.seq;
        });
    } else if (mode == "size") {
        sort(selected.begin(), selected.end(), [](const Link &a, const Link &b) {
            if (a.size != b.size) return a.size > b.size;
            if (a.score != b.score) return a.score > b.score;
            return a.seq < b.seq;
        });
    } else if (mode == "color") {
        sort(selected.begin(), selected.end(), [](const Link &a, const Link &b) {
            if (a.color != b.color) return a.color < b.color;
            if (a.score != b.score) return a.score > b.score;
            return a.seq < b.seq;
        });
    } else {
        sort(selected.begin(), selected.end(), [](const Link &a, const Link &b) {
            return a.seq < b.seq;
        });
    }
    if (static_cast<int>(selected.size()) > limit) selected.resize(static_cast<size_t>(limit));
    return selected;
}

bool engine::search_valid_sort(const string &mode) {
    return mode == "id" || mode == "score" || mode == "size" || mode == "color";
}
