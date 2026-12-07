#include "app.hpp"

using namespace std;

bool compareItems(const Item &a, const Item &b, const string &key) {
    if (key == "name") {
        string left = lowerAscii(a.name);
        string right = lowerAscii(b.name);
        if (left != right) {
            return left < right;
        }
        return a.id < b.id;
    }
    if (key == "value") {
        long long left = a.total();
        long long right = b.total();
        if (left != right) {
            return left > right;
        }
        return a.id < b.id;
    }
    if (key == "qty") {
        if (a.qty != b.qty) {
            return a.qty > b.qty;
        }
        return a.id < b.id;
    }
    if (key == "expires") {
        if (a.expires != b.expires) {
            return a.expires < b.expires;
        }
        return a.id < b.id;
    }
    return a.id < b.id;
}

vector<Item> sortItems(const vector<Item> &items, const string &key) {
    vector<Item> ordered = items;
    sort(ordered.begin(), ordered.end(),
         [&key](const Item &a, const Item &b) {
             return compareItems(a, b, key);
         });
    return ordered;
}

int bestIndex(const vector<Item> &items) {
    if (items.empty()) {
        return -1;
    }
    int best = 0;
    for (int i = 1; i < (int)items.size(); i++) {
        if (items[i].total() > items[best].total()) {
            best = i;
            continue;
        }
        if (items[i].total() == items[best].total() && items[i].id < items[best].id) {
            best = i;
        }
    }
    return best;
}

vector<Item> topK(const vector<Item> &items, int limit) {
    vector<Item> out;
    for (int i = 0; i < (int)items.size(); i++) {
        if ((int)out.size() >= limit) {
            break;
        }
        out.push_back(items[i]);
    }
    return out;
}
