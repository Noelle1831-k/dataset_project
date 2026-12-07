#include "app.hpp"

using namespace std;

static string join_from(const Args &args, size_t start) {
    string text;
    for (size_t i = start; i < args.size(); i++) {
        if (i > start) {
            text.push_back(' ');
        }
        text += args[i];
    }
    return text;
}

Rows op_add(Store &st, History &hist, const Args &args) {
    if (args.size() < 6) {
        return Rows{"ERR SYNTAX"};
    }
    int chars = 0;
    int score = 0;
    string desc = join_from(args, 5);
    if (!valid_id(args[0]) || !valid_tag(args[1]) || !valid_lang(args[2])) {
        return Rows{"ERR ARG"};
    }
    if (!parse_int(args[3], chars) || !parse_int(args[4], score)) {
        return Rows{"ERR ARG"};
    }
    if (!in_range(chars, 0, 1000000) || !in_range(score, 0, 10000)) {
        return Rows{"ERR ARG"};
    }
    if (!valid_text(desc, MAX_DESC_LEN)) {
        return Rows{"ERR ARG"};
    }
    if (get_item(st, args[0]) != nullptr) {
        return Rows{"ERR DUP"};
    }
    if (is_full(st)) {
        return Rows{"ERR FULL"};
    }
    hist_record(hist, "ADD", args[0], nullptr);
    put_item(st, make_item(args[0], args[1], args[2], chars, score, desc));
    return Rows{"OK ADD " + args[0] + " " + to_string(snippet_count(st))};
}

Rows op_upd(Store &st, History &hist, const Args &args) {
    if (args.size() < 4) {
        return Rows{"ERR SYNTAX"};
    }
    int chars = 0;
    int score = 0;
    string desc = join_from(args, 3);
    if (!valid_id(args[0])) {
        return Rows{"ERR ARG"};
    }
    if (!parse_int(args[1], chars) || !parse_int(args[2], score)) {
        return Rows{"ERR ARG"};
    }
    if (!in_range(chars, 0, 1000000) || !in_range(score, 0, 10000)) {
        return Rows{"ERR ARG"};
    }
    if (!valid_text(desc, MAX_DESC_LEN)) {
        return Rows{"ERR ARG"};
    }
    Item *item = get_item(st, args[0]);
    if (item == nullptr) {
        return Rows{"ERR NOTFOUND"};
    }
    hist_record(hist, "UPD", args[0], item);
    item->chars = chars;
    item->score = score;
    item->desc = desc;
    return Rows{"OK UPD " + args[0] + " " + to_string(score)};
}

Rows op_retag(Store &st, History &hist, const Args &args) {
    if (args.size() != 2) {
        return Rows{"ERR SYNTAX"};
    }
    if (!valid_id(args[0]) || !valid_tag(args[1])) {
        return Rows{"ERR ARG"};
    }
    Item *item = get_item(st, args[0]);
    if (item == nullptr) {
        return Rows{"ERR NOTFOUND"};
    }
    hist_record(hist, "RETAG", args[0], item);
    item->tag = args[1];
    return Rows{"OK RETAG " + args[0] + " " + args[1]};
}

Rows op_del(Store &st, History &hist, const Args &args) {
    if (args.size() != 1) {
        return Rows{"ERR SYNTAX"};
    }
    if (!valid_id(args[0])) {
        return Rows{"ERR ARG"};
    }
    Item *item = get_item(st, args[0]);
    if (item == nullptr) {
        return Rows{"ERR NOTFOUND"};
    }
    hist_record(hist, "DEL", args[0], item);
    drop_item(st, args[0]);
    return Rows{"OK DEL " + args[0] + " " + to_string(snippet_count(st))};
}
