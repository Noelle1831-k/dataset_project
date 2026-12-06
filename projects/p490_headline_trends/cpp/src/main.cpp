#include "app.hpp"
using namespace std;

static string upper_text(const string &text) {
    string out = text;
    for (size_t i = 0; i < out.size(); i += 1) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = (char) (out[i] - 32);
        }
    }
    return out;
}

static vector<string> one(const string &line) {
    vector<string> out;
    out.push_back(line);
    return out;
}

static vector<string> handle_trend(Globals &g, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return one("ERR BAD_ARGS");
    }
    long long limit = 0;
    if (!parse_int(tokens[1], limit)) {
        return one("ERR BAD_NUM");
    }
    if (limit < 1) {
        return one("ERR BAD_K");
    }
    vector<Item> items = top_k(g, limit);
    vector<string> out;
    out.push_back("TREND " + to_string((long long) items.size()));
    for (size_t i = 0; i < items.size(); i += 1) {
        out.push_back(to_string((long long) i + 1) + " " + items[i].ident + " "
                      + to_string(score_of(items[i], g.clock)));
    }
    return out;
}

static vector<string> handle_list(Globals &g, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return one("ERR BAD_ARGS");
    }
    string category = tokens[1];
    if (category != "*" && !is_valid_category(category)) {
        return one("ERR BAD_CATEGORY");
    }
    long long floor_score = 0;
    if (!parse_int(tokens[2], floor_score)) {
        return one("ERR BAD_NUM");
    }
    ScoreList picked = list_articles(g, category, floor_score);
    vector<string> out;
    out.push_back("LIST " + to_string((long long) picked.size()));
    for (size_t i = 0; i < picked.size(); i += 1) {
        out.push_back(to_string((long long) i + 1) + " " + picked[i].second + " "
                      + to_string(picked[i].first));
    }
    return out;
}

static vector<string> handle_score(Globals &g, const vector<string> &tokens) {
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
    long long age = g.clock - item->created_at;
    if (age < 0) {
        age = 0;
    }
    string line = "SCORE " + ident + " " + to_string(score_of(*item, g.clock))
        + " " + to_string(item->views) + " " + to_string(item->sentiment)
        + " " + to_string(item->reactions) + " " + to_string(age)
        + " " + item->category;
    return one(line);
}

static vector<string> handle_relate(Globals &g, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return one("ERR BAD_ARGS");
    }
    string ident = tokens[1];
    if (!is_valid_id(ident)) {
        return one("ERR BAD_ID");
    }
    if (find_item(g, ident) == NULL) {
        return one("ERR NO_ID");
    }
    long long limit = 0;
    if (!parse_int(tokens[2], limit)) {
        return one("ERR BAD_NUM");
    }
    if (limit < 1) {
        return one("ERR BAD_K");
    }
    ScoreList picked = related(g, ident, limit);
    vector<string> out;
    out.push_back("RELATE " + to_string((long long) picked.size()));
    for (size_t i = 0; i < picked.size(); i += 1) {
        out.push_back(to_string((long long) i + 1) + " " + picked[i].second + " "
                      + to_string(picked[i].first));
    }
    return out;
}

static vector<string> dispatch(Globals &g, History &h,
                               const vector<string> &tokens) {
    if (tokens.empty()) {
        return vector<string>();
    }
    string command = upper_text(tokens[0]);
    if (command == "ADD") {
        return cmd_add(g, h, tokens);
    }
    if (command == "VIEW") {
        return cmd_view(g, h, tokens);
    }
    if (command == "REACT") {
        return cmd_react(g, h, tokens);
    }
    if (command == "DEL") {
        return cmd_del(g, h, tokens);
    }
    if (command == "TREND") {
        return handle_trend(g, tokens);
    }
    if (command == "LIST") {
        return handle_list(g, tokens);
    }
    if (command == "SCORE") {
        return handle_score(g, tokens);
    }
    if (command == "RELATE") {
        return handle_relate(g, tokens);
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            return one("ERR BAD_ARGS");
        }
        return one(stats_line(g));
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return one("ERR BAD_ARGS");
        }
        Frame frame;
        if (!undo_last(g, h, frame)) {
            return one("ERR EMPTY_HISTORY");
        }
        string op_name = "UPD";
        if (frame.op == OP_ADD) {
            op_name = "ADD";
        }
        if (frame.op == OP_DEL) {
            op_name = "DEL";
        }
        return one("UNDO " + op_name + " " + frame.snapshot.ident);
    }
    return one("ERR BAD_CMD");
}

int main(void) {
    Globals g;
    History h;
    store_init(g);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_tokens(line);
        if (!tokens.empty() && upper_text(tokens[0]) == "QUIT") {
            break;
        }
        vector<string> produced = dispatch(g, h, tokens);
        for (size_t i = 0; i < produced.size(); i += 1) {
            cout << produced[i] << "\n";
        }
    }
    return 0;
}
