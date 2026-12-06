#include "app.hpp"

using namespace std;

static bool matches(const Item &rec, const string &medium, const string &culture) {
    if (medium != "*" && rec.medium != medium) {
        return false;
    }
    if (culture != "*" && rec.culture != culture) {
        return false;
    }
    return true;
}

vector<Item> filterItems(Store &st, const string &medium, const string &culture) {
    vector<Item> out;
    for (const Item &rec : st.ordered()) {
        if (matches(rec, medium, culture)) {
            out.push_back(rec);
        }
    }
    return out;
}

vector<string> renderList(const vector<Item> &rows) {
    vector<string> lines;
    lines.push_back("LIST " + to_string(rows.size()));
    for (const Item &rec : rows) {
        lines.push_back("ROW " + rec.id + " " + rec.medium + " " + rec.culture + " " +
                        to_string(rec.year) + " " + to_string(rec.score));
    }
    return lines;
}
