#include "app.hpp"
using namespace std;

static const char *PUNCT = ".,!?:;'\"()[]-";

static bool is_short_punct(char ch) {
    return strchr(PUNCT, ch) != NULL;
}

vector<string> keywords_of(const string &title) {
    vector<string> found;
    string current;
    size_t index = 0;
    while (index <= title.size()) {
        char ch = index < title.size() ? title[index] : ' ';
        if (ch == ' ') {
            string token;
            for (size_t i = 0; i < current.size(); i += 1) {
                char raw = current[i];
                char low = raw;
                if (raw >= 'A' && raw <= 'Z') {
                    low = (char) (raw + 32);
                }
                if (!is_short_punct(low)) {
                    token.push_back(low);
                }
            }
            if (token.size() >= 3) {
                found.push_back(token);
            }
            current.clear();
        } else {
            current.push_back(ch);
        }
        index += 1;
    }
    sort(found.begin(), found.end());
    found.erase(unique(found.begin(), found.end()), found.end());
    return found;
}

long long jaccard_bp(const vector<string> &left, const vector<string> &right) {
    if (left.empty() || right.empty()) {
        return 0;
    }
    long long inter = 0;
    for (size_t i = 0; i < left.size(); i += 1) {
        if (binary_search(right.begin(), right.end(), left[i])) {
            inter += 1;
        }
    }
    long long total = (long long) left.size() + (long long) right.size() - inter;
    if (total <= 0) {
        return 0;
    }
    return (inter * 1000) / total;
}

static bool pair_before(const pair<long long, string> &left,
                        const pair<long long, string> &right) {
    if (left.first != right.first) {
        return left.first > right.first;
    }
    return left.second < right.second;
}

ScoreList list_articles(Globals &g, const string &category,
                        long long min_score) {
    ScoreList picked;
    for (size_t i = 0; i < g.items.size(); i += 1) {
        Item &item = g.items[i];
        if (category != "*" && item.category != category) {
            continue;
        }
        long long score = score_of(item, g.clock);
        if (score < min_score) {
            continue;
        }
        picked.push_back(make_pair(score, item.ident));
    }
    sort(picked.begin(), picked.end(), pair_before);
    return picked;
}

ScoreList related(Globals &g, const string &ident, long long limit) {
    ScoreList scored;
    Item *anchor = find_item(g, ident);
    if (anchor == NULL) {
        return scored;
    }
    vector<string> base = keywords_of(anchor->title);
    for (size_t i = 0; i < g.items.size(); i += 1) {
        Item &other = g.items[i];
        if (other.ident == ident) {
            continue;
        }
        if (other.category != anchor->category) {
            continue;
        }
        long long share = jaccard_bp(base, keywords_of(other.title));
        if (share <= 0) {
            continue;
        }
        scored.push_back(make_pair(share, other.ident));
    }
    sort(scored.begin(), scored.end(), pair_before);
    if (limit >= 0 && limit < (long long) scored.size()) {
        scored.resize((size_t) limit);
    }
    return scored;
}
