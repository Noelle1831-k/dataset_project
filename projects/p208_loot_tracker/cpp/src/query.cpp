#include "app.hpp"

using namespace std;

ListPlan::ListPlan() {
    cat = "";
    sortKey = "";
    limit = 0;
    substr = "";
}

bool parseList(const vector<string> &tokens, ListPlan &plan) {
    if (tokens.size() != 4) {
        return false;
    }
    const string &cat = tokens[0];
    if (cat != "ALL" && !isToken(cat)) {
        return false;
    }
    string sort_key = lowerAscii(tokens[1]);
    if (sort_key != "id" && sort_key != "name" && sort_key != "value" &&
        sort_key != "qty" && sort_key != "expires") {
        return false;
    }
    long long limit = 0;
    if (!parseIntStrict(tokens[2], limit) || !inRange(limit, 1, MAX_LIMIT)) {
        return false;
    }
    const string &substr = tokens[3];
    if (substr != "-" && !isToken(substr)) {
        return false;
    }
    plan.cat = cat;
    plan.sortKey = sort_key;
    plan.limit = (int)limit;
    plan.substr = substr;
    return true;
}

bool matchCategory(const Item &item, const string &cat) {
    if (cat == "ALL") {
        return true;
    }
    return item.cat == cat;
}

bool matchName(const Item &item, const string &substr) {
    if (substr == "-") {
        return true;
    }
    string haystack = lowerAscii(item.name);
    string needle = lowerAscii(substr);
    return haystack.find(needle) != string::npos;
}

vector<Item> filterItems(Store &store, const string &cat, const string &substr) {
    vector<Item> selected;
    for (int i = 0; i < (int)store.items.size(); i++) {
        const Item &item = store.items[i];
        if (!matchCategory(item, cat)) {
            continue;
        }
        if (!matchName(item, substr)) {
            continue;
        }
        selected.push_back(item);
    }
    return selected;
}

string formatRow(const Item &item) {
    char buf[256];
    snprintf(buf, sizeof(buf), "%d %s %s %d %d %lld %d %s", item.id, item.name.c_str(),
             item.cat.c_str(), item.qty, item.value, item.total(), item.expires,
             item.status().c_str());
    return string(buf);
}

Reply runList(Store &store, const vector<string> &tokens) {
    Reply reply;
    ListPlan plan;
    if (!parseList(tokens, plan)) {
        reply.err = "ARG";
        return reply;
    }
    vector<Item> selected = filterItems(store, plan.cat, plan.substr);
    vector<Item> ordered = sortItems(selected, plan.sortKey);
    vector<Item> shown = topK(ordered, plan.limit);
    reply.lines.push_back("LIST " + to_string((long long)shown.size()));
    for (int i = 0; i < (int)shown.size(); i++) {
        reply.lines.push_back(formatRow(shown[i]));
    }
    return reply;
}
