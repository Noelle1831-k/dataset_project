#include "app.hpp"

bool append_line(Engine &e, const std::string &bid, const std::string &text,
                 std::string &code, long long &count) {
    Buffer *b = get_buffer(e, bid);
    if (b == NULL) {
        code = "NO_BUF";
        return false;
    }
    if (text.empty()) {
        code = "EMPTY_TEXT";
        return false;
    }
    if ((int)b->lines.size() >= MAX_LINES) {
        code = "LIMIT";
        return false;
    }
    history_push(b);
    b->lines.push_back(text);
    b->rev += 1;
    count = (long long)b->lines.size();
    code = "";
    return true;
}

void space_of(const Style &st, int depth, std::string &out) {
    int count = st.indent * depth;
    out.clear();
    while (count > 0) {
        out.push_back(' ');
        count -= 1;
    }
}

void wrap_line(const Style &st, int depth, const std::string &text,
               std::vector<std::string> &out) {
    std::string prefix;
    std::string cont;
    space_of(st, depth, prefix);
    space_of(st, depth + 1, cont);
    std::string cur = text;
    std::string pre = prefix;
    int guard = 0;
    while ((int)(pre.size() + cur.size()) > st.maxwidth && guard < 64) {
        int room = st.maxwidth - (int)pre.size();
        if (room <= 0) {
            break;
        }
        size_t cut = cur.rfind(" ", (size_t)room);
        if (cut == std::string::npos || (int)cut <= 0) {
            break;
        }
        out.push_back(pre + cur.substr(0, cut));
        cur = cur.substr(cut + 1);
        while (!cur.empty() && cur[0] == ' ') {
            cur.erase(0, 1);
        }
        pre = cont;
        guard += 1;
    }
    out.push_back(pre + cur);
}

void shape_line(const Style &st, int depth, const std::string &text,
                std::vector<std::pair<int, std::string> > &units,
                int &next_depth) {
    int close = 0;
    while (close < (int)text.size() && text[close] == '}') {
        close += 1;
    }
    if (close > 0) {
        depth = depth - close > 0 ? depth - close : 0;
    }
    std::string rest = trim_copy(text.substr(close));
    units.clear();
    if (close > 0 && !rest.empty() && st.brace == "allman") {
        units.push_back(std::make_pair(depth, std::string(close, '}')));
        units.push_back(std::make_pair(depth, rest));
    } else {
        std::string body = std::string(close, '}');
        if (!rest.empty()) {
            body = body.empty() ? rest : body + " " + rest;
        }
        units.push_back(std::make_pair(depth, body));
    }
    std::vector<std::pair<int, std::string> > shaped;
    for (size_t i = 0; i < units.size(); i += 1) {
        int d = units[i].first;
        std::string t = units[i].second;
        if (st.brace == "allman" && t != "{" && t.size() > 0 &&
            t[t.size() - 1] == '{') {
            std::string head = trim_copy(t.substr(0, t.size() - 1));
            if (!head.empty()) {
                shaped.push_back(std::make_pair(d, head));
            }
            shaped.push_back(std::make_pair(d, std::string("{")));
        } else {
            shaped.push_back(std::make_pair(d, t));
        }
    }
    int opens = 0;
    int closes = 0;
    count_braces(text, opens, closes);
    next_depth = depth + opens - (closes - close);
    if (next_depth < 0) {
        next_depth = 0;
    }
    units = shaped;
}

bool format_buffer(Engine &e, const std::string &bid, std::string &code,
                   long long &count, long long &chars) {
    Buffer *b = get_buffer(e, bid);
    if (b == NULL) {
        code = "NO_BUF";
        return false;
    }
    Style *st = style_of(e, b);
    if (st == NULL) {
        code = "NO_STYLE";
        return false;
    }
    history_push(b);
    std::vector<std::string> out;
    int depth = 0;
    int pending_blank = 0;
    for (size_t i = 0; i < b->lines.size(); i += 1) {
        std::string text = collapse_ws(b->lines[i]);
        if (text.empty()) {
            if (!out.empty()) {
                pending_blank = 1;
            }
            continue;
        }
        if (pending_blank) {
            out.push_back(std::string(""));
            pending_blank = 0;
        }
        std::vector<std::pair<int, std::string> > units;
        shape_line(*st, depth, text, units, depth);
        for (size_t u = 0; u < units.size(); u += 1) {
            int d = units[u].first;
            std::string t = units[u].second;
            if (st->brace == "knr" && t == "{" && !out.empty() &&
                out.back() != "") {
                std::string merged = out.back() + " {";
                if ((int)merged.size() <= st->maxwidth) {
                    out.back() = merged;
                    continue;
                }
            }
            std::vector<std::string> wrapped;
            wrap_line(*st, d, t, wrapped);
            for (size_t w = 0; w < wrapped.size(); w += 1) {
                out.push_back(wrapped[w]);
            }
        }
    }
    while (!out.empty() && out.back() == "") {
        out.pop_back();
    }
    b->lines = out;
    b->rev += 1;
    count = (long long)out.size();
    chars = total_chars(b);
    code = "";
    return true;
}
