#include "app.hpp"

static bool read_fields(const std::string &tail, int count,
                        std::vector<std::string> &toks) {
    toks.clear();
    std::string rest = tail;
    for (int i = 0; i < count; i += 1) {
        std::string tok;
        std::string next;
        take_token(rest, tok, next);
        toks.push_back(tok);
        rest = next;
    }
    return trim_copy(rest).empty();
}

static std::string upper_copy(const std::string &s) {
    std::string out = s;
    for (size_t i = 0; i < out.size(); i += 1) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = (char)(out[i] - 32);
        }
    }
    return out;
}

static void handle_define(Engine &e, const std::string &line,
                          std::vector<std::string> &out) {
    std::string cmd;
    std::string sid;
    std::string tail;
    split_args(line, cmd, sid, tail);
    if (sid.empty()) {
        out.push_back("ERR SYNTAX");
        return;
    }
    std::vector<std::string> f;
    if (!read_fields(tail, 3, f)) {
        out.push_back("ERR SYNTAX");
        return;
    }
    long long indent = 0;
    long long maxwidth = 0;
    if (!parse_int(f[0], indent) || !parse_int(f[1], maxwidth)) {
        out.push_back("ERR SYNTAX");
        return;
    }
    std::string code;
    if (!define_style(e, sid, (int)indent, (int)maxwidth, f[2], code)) {
        out.push_back("ERR " + code);
        return;
    }
    out.push_back("OK DEFINE " + sid + " " + std::to_string(indent) + " " +
                  std::to_string(maxwidth) + " " + f[2]);
}

static void handle_load(Engine &e, const std::string &line,
                        std::vector<std::string> &out) {
    std::string cmd;
    std::string bid;
    std::string tail;
    split_args(line, cmd, bid, tail);
    if (bid.empty()) {
        out.push_back("ERR SYNTAX");
        return;
    }
    std::vector<std::string> f;
    if (!read_fields(tail, 2, f)) {
        out.push_back("ERR SYNTAX");
        return;
    }
    std::string code;
    if (!load_buffer(e, bid, f[0], f[1], code)) {
        out.push_back("ERR " + code);
        return;
    }
    out.push_back("OK LOAD " + bid + " " + f[0] + " " + f[1]);
}

static void handle_append(Engine &e, const std::string &line,
                          std::vector<std::string> &out) {
    std::string cmd;
    std::string bid;
    std::string text;
    split_args(line, cmd, bid, text);
    if (bid.empty()) {
        out.push_back("ERR SYNTAX");
        return;
    }
    std::string code;
    long long count = 0;
    if (!append_line(e, bid, text, code, count)) {
        out.push_back("ERR " + code);
        return;
    }
    out.push_back("OK APPEND " + bid + " " + std::to_string(count));
}

static void handle_format(Engine &e, const std::string &line,
                          std::vector<std::string> &out) {
    std::string cmd;
    std::string bid;
    std::string text;
    split_args(line, cmd, bid, text);
    if (!trim_copy(text).empty()) {
        out.push_back("ERR SYNTAX");
        return;
    }
    std::string code;
    long long count = 0;
    long long chars = 0;
    if (!format_buffer(e, bid, code, count, chars)) {
        out.push_back("ERR " + code);
        return;
    }
    out.push_back("OK FORMAT " + bid + " " + std::to_string(count) + " " +
                  std::to_string(chars));
}

static void handle_check(Engine &e, const std::string &line,
                         std::vector<std::string> &out) {
    std::string cmd;
    std::string bid;
    std::string text;
    split_args(line, cmd, bid, text);
    if (!trim_copy(text).empty()) {
        out.push_back("ERR SYNTAX");
        return;
    }
    Buffer *b = get_buffer(e, bid);
    if (b == NULL) {
        out.push_back("ERR NO_BUF");
        return;
    }
    Style *st = style_of(e, b);
    if (st == NULL) {
        out.push_back("ERR NO_STYLE");
        return;
    }
    std::vector<std::pair<int, std::string> > found;
    find_issues(b, *st, found);
    out.push_back("CHECK " + bid + " " + std::to_string((long long)found.size()));
    for (size_t i = 0; i < found.size(); i += 1) {
        out.push_back("ISSUE " + std::to_string(found[i].first) + " " +
                      found[i].second);
    }
}

static void handle_undo(Engine &e, const std::string &line,
                        std::vector<std::string> &out) {
    std::string cmd;
    std::string bid;
    std::string tail;
    split_args(line, cmd, bid, tail);
    if (bid.empty()) {
        out.push_back("ERR SYNTAX");
        return;
    }
    long long n = 1;
    if (!trim_copy(tail).empty()) {
        std::vector<std::string> f;
        if (!read_fields(tail, 1, f)) {
            out.push_back("ERR SYNTAX");
            return;
        }
        if (!parse_int(f[0], n)) {
            out.push_back("ERR SYNTAX");
            return;
        }
    }
    std::string code;
    long long rev = 0;
    long long count = 0;
    if (!undo_buffer(e, bid, n, code, rev, count)) {
        out.push_back("ERR " + code);
        return;
    }
    out.push_back("OK UNDO " + bid + " " + std::to_string(rev) + " " +
                  std::to_string(count));
}

static void handle_list(Engine &e, const std::string &line,
                        std::vector<std::string> &out) {
    std::string cmd;
    std::string lang;
    std::string tail;
    split_args(line, cmd, lang, tail);
    if (lang.empty()) {
        out.push_back("ERR SYNTAX");
        return;
    }
    std::vector<std::string> f;
    if (!read_fields(tail, 2, f)) {
        out.push_back("ERR SYNTAX");
        return;
    }
    long long k = 0;
    if (!parse_int(f[1], k) || k < 1 || k > 1000) {
        out.push_back("ERR RANGE");
        return;
    }
    if (!valid_filter(lang)) {
        out.push_back("ERR BAD_LANG");
        return;
    }
    if (!valid_key(f[0])) {
        out.push_back("ERR BAD_KEY");
        return;
    }
    std::vector<Buffer *> selected;
    select_lang(e, lang, selected);
    std::vector<Row> rows;
    build_rows(e, selected, rows);
    top_rows(rows, f[0], k);
    out.push_back("LIST " + std::to_string((long long)rows.size()));
    for (size_t i = 0; i < rows.size(); i += 1) {
        Buffer *b = rows[i].buf;
        out.push_back("BUF " + b->bid + " " + b->lang + " " + b->sid + " " +
                      std::to_string(rows[i].lines) + " " +
                      std::to_string(rows[i].chars) + " " +
                      std::to_string(rows[i].issues));
    }
}

static void handle_stats(Engine &e, const std::string &line,
                         std::vector<std::string> &out) {
    std::string cmd;
    std::string rest;
    split_head(line, cmd, rest);
    if (!rest.empty()) {
        out.push_back("ERR SYNTAX");
        return;
    }
    Stats st = compute_stats(e);
    out.push_back("STATS " + std::to_string(st.buffers) + " " +
                  std::to_string(st.styles) + " " + std::to_string(st.lines) +
                  " " + std::to_string(st.chars) + " " +
                  std::to_string(st.mean) + " " + std::to_string(st.median) +
                  " " + std::to_string(st.biggest));
}

static void dispatch(Engine &e, const std::string &cmd,
                     const std::string &line,
                     std::vector<std::string> &out) {
    std::string upper = upper_copy(cmd);
    if (upper == "DEFINE") {
        handle_define(e, line, out);
    } else if (upper == "LOAD") {
        handle_load(e, line, out);
    } else if (upper == "APPEND") {
        handle_append(e, line, out);
    } else if (upper == "FORMAT") {
        handle_format(e, line, out);
    } else if (upper == "CHECK") {
        handle_check(e, line, out);
    } else if (upper == "UNDO") {
        handle_undo(e, line, out);
    } else if (upper == "LIST") {
        handle_list(e, line, out);
    } else if (upper == "STATS") {
        handle_stats(e, line, out);
    } else {
        out.push_back("ERR UNKNOWN_CMD");
    }
}

int main(void) {
    Engine engine;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string cmd;
        std::string rest;
        split_head(line, cmd, rest);
        std::string trimmed = trim_copy(line);
        if (trimmed.empty()) {
            continue;
        }
        if (trimmed == "QUIT") {
            break;
        }
        std::vector<std::string> out;
        dispatch(engine, cmd, line, out);
        for (size_t i = 0; i < out.size(); i += 1) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}
