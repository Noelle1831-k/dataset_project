#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Style {
    std::string sid;
    int indent;
    int maxwidth;
    std::string brace;
};

struct Snapshot {
    std::vector<std::string> lines;
    long long rev;
};

struct Buffer {
    std::string bid;
    std::string sid;
    std::string lang;
    std::vector<std::string> lines;
    long long rev;
    std::vector<Snapshot> stack;
};

struct Engine {
    std::map<std::string, Style> styles;
    std::map<std::string, Buffer> buffers;
};

struct Row {
    Buffer *buf;
    long long lines;
    long long chars;
    long long issues;
};

struct Stats {
    long long buffers;
    long long styles;
    long long lines;
    long long chars;
    long long mean;
    long long median;
    long long biggest;
};

const int MAX_STYLES = 32;
const int MAX_BUFFERS = 64;
const int MAX_LINES = 400;
const int MAX_HISTORY = 64;

bool is_space_char(char ch);
void split_head(const std::string &line, std::string &cmd, std::string &rest);
void split_args(const std::string &line, std::string &cmd, std::string &arg,
                std::string &text);
void take_token(const std::string &rest, std::string &tok, std::string &tail);
bool parse_int(const std::string &tok, long long &value);
bool valid_id(const std::string &s);
std::string trim_copy(const std::string &s);
std::string collapse_ws(const std::string &s);
void count_braces(const std::string &s, int &opens, int &closes);
bool valid_lang(const std::string &s);
bool valid_brace(const std::string &s);

bool define_style(Engine &e, const std::string &sid, int indent, int maxwidth,
                  const std::string &brace, std::string &code);
bool load_buffer(Engine &e, const std::string &bid, const std::string &sid,
                 const std::string &lang, std::string &code);
Buffer *get_buffer(Engine &e, const std::string &bid);
Style *style_of(Engine &e, Buffer *b);
long long total_chars(Buffer *b);

void history_push(Buffer *b);
bool undo_buffer(Engine &e, const std::string &bid, long long n,
                 std::string &code, long long &rev, long long &count);
bool append_line(Engine &e, const std::string &bid, const std::string &text,
                 std::string &code, long long &count);
void space_of(const Style &st, int depth, std::string &out);
void wrap_line(const Style &st, int depth, const std::string &text,
               std::vector<std::string> &out);
void shape_line(const Style &st, int depth, const std::string &text,
                std::vector<std::pair<int, std::string> > &units,
                int &next_depth);
bool format_buffer(Engine &e, const std::string &bid, std::string &code,
                   long long &count, long long &chars);

void select_lang(Engine &e, const std::string &lang,
                 std::vector<Buffer *> &out);
bool valid_filter(const std::string &lang);
void styles_in_use(Engine &e, std::vector<std::string> &out);
long long line_matches(Buffer *b, const std::string &needle);
long long revision_span(Engine &e);

bool valid_key(const std::string &key);
long long metric(const Row &row, const std::string &key);
void rank_rows(std::vector<Row> &rows, const std::string &key);
void top_rows(std::vector<Row> &rows, const std::string &key, long long k);

void find_issues(Buffer *b, const Style &st,
                 std::vector<std::pair<int, std::string> > &found);
long long issue_count(Engine &e, Buffer *b);
void build_rows(Engine &e, const std::vector<Buffer *> &buffers,
                std::vector<Row> &rows);
Stats compute_stats(Engine &e);

#endif
