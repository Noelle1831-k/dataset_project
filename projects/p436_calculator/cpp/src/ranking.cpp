#include "app.hpp"

using namespace std;

bool precedes(const pair<string, long long> &left, const pair<string, long long> &right) {
    if (left.second != right.second) {
        return left.second > right.second;
    }
    if (left.first != right.first) {
        return left.first < right.first;
    }
    return false;
}

void sort_ranked(vector<pair<string, long long> > &items) {
    int total = (int)items.size();
    for (int i = 1; i < total; i += 1) {
        pair<string, long long> key = items[i];
        int j = i - 1;
        while (j >= 0 && precedes(key, items[j])) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = key;
    }
}

vector<string> rank_lines(const vector<pair<string, long long> > &items, int k) {
    vector<string> lines;
    if (k <= 0) {
        return lines;
    }
    vector<pair<string, long long> > ranked = items;
    sort_ranked(ranked);
    int pos = 1;
    for (int i = 0; i < (int)ranked.size(); i += 1) {
        if (pos > k) {
            break;
        }
        lines.push_back("R " + to_string(pos) + " " + ranked[i].first + " " + to_string(ranked[i].second));
        pos += 1;
    }
    return lines;
}
