#include "app.hpp"
using namespace std;

static const long long SENT_MIN = -10000;
static const long long SENT_MAX = 10000;
static const long long MAX_VIEWS = 1000000000000LL;

static vector<string> one(const string &line) {
    vector<string> out;
    out.push_back(line);
    return out;
}

static bool take_int(const vector<string> &tokens, size_t index,
                     long long &value) {
    if (index >= tokens.size()) {
        return false;
    }
    return parse_int(tokens[index], value);
}

static string title_of(const vector<string> &tokens) {
    string title;
    for (size_t i = 5; i < tokens.size(); i += 1) {
        if (i > 5) {
            title += " ";
        }
        title += tokens[i];
    }
    return title;
}

vector<string> cmd_add(Globals &g, History &h,
                       const vector<string> &tokens) {
    if (tokens.size() < 6) {
        return one("ERR BAD_ARGS");
    }
    string ident = tokens[1];
    if (!is_valid_id(ident)) {
        return one("ERR BAD_ID");
    }
    string category = tokens[2];
    if (!is_valid_category(category)) {
        return one("ERR BAD_CATEGORY");
    }
    long long sentiment = 0;
    if (!take_int(tokens, 3, sentiment)) {
        return one("ERR BAD_NUM");
    }
    if (sentiment < SENT_MIN || sentiment > SENT_MAX) {
        return one("ERR BAD_SENT");
    }
    long long views = 0;
    if (!take_int(tokens, 4, views)) {
        return one("ERR BAD_NUM");
    }
    if (views < 0) {
        return one("ERR BAD_VIEWS");
    }
    if (find_item(g, ident) != NULL) {
        return one("ERR DUP_ID");
    }
    Item item;
    item.ident = ident;
    item.category = category;
    item.title = title_of(tokens);
    item.sentiment = sentiment;
    item.views = views;
    item.reactions = 0;
    item.created_at = tick(g);
    insert_item(g, item);
    record_frame(h, OP_ADD, item);
    return one("OK ADD " + ident + " " + to_string(score_of(item, g.clock)));
}

vector<string> cmd_view(Globals &g, History &h,
                        const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return one("ERR BAD_ARGS");
    }
    string ident = tokens[1];
    if (!is_valid_id(ident)) {
        return one("ERR BAD_ID");
    }
    Item *item = find_item(g, ident);
    if (item == NULL) {
        return one("ERR NO_ID");
    }
    long long amount = 0;
    if (!take_int(tokens, 2, amount)) {
        return one("ERR BAD_NUM");
    }
    if (amount < 0) {
        return one("ERR BAD_VIEWS");
    }
    record_frame(h, OP_UPD, *item);
    tick(g);
    item->views += amount;
    if (item->views > MAX_VIEWS) {
        item->views = MAX_VIEWS;
    }
    string line = "OK VIEW " + ident + " " + to_string(item->views) + " "
        + to_string(score_of(*item, g.clock));
    return one(line);
}

vector<string> cmd_react(Globals &g, History &h,
                         const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return one("ERR BAD_ARGS");
    }
    string ident = tokens[1];
    if (!is_valid_id(ident)) {
        return one("ERR BAD_ID");
    }
    Item *item = find_item(g, ident);
    if (item == NULL) {
        return one("ERR NO_ID");
    }
    long long delta = 0;
    if (!take_int(tokens, 2, delta)) {
        return one("ERR BAD_NUM");
    }
    record_frame(h, OP_UPD, *item);
    tick(g);
    item->sentiment = clamp_ll(item->sentiment + delta, SENT_MIN, SENT_MAX);
    item->reactions += 1;
    string line = "OK REACT " + ident + " " + to_string(item->sentiment) + " "
        + to_string(score_of(*item, g.clock));
    return one(line);
}

vector<string> cmd_del(Globals &g, History &h,
                       const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return one("ERR BAD_ARGS");
    }
    string ident = tokens[1];
    if (!is_valid_id(ident)) {
        return one("ERR BAD_ID");
    }
    Item *item = find_item(g, ident);
    if (item == NULL) {
        return one("ERR NO_ID");
    }
    record_frame(h, OP_DEL, *item);
    tick(g);
    remove_item(g, ident);
    return one("OK DEL " + ident);
}
