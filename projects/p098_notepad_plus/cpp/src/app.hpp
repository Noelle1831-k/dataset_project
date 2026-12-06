#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

struct Doc {
    int doc_id;
    std::string title;
    std::vector<std::string> lines;
};

struct Workspace {
    std::vector<Doc> docs;
};

struct HistoryEntry {
    int doc_id;
    bool existed;
    Doc snapshot;
};

struct History {
    std::vector<HistoryEntry> entries;
};

struct SearchResult {
    int total;
    int line;
    int col;
};

struct Stats {
    int lines;
    int chars;
    int words;
    int longest;
    int indent;
    int empty;
    int score;
};

struct RankRow {
    int score;
    int doc_id;
    std::string title;
};

std::string strip_eol(const std::string &raw);
bool line_blank(const std::string &line);
bool split_head(const std::string &line, int count, std::vector<std::string> &fields, std::string &rest);
bool parse_uint(const std::string &token, int &value);
bool fixed_fields(const std::string &line, int count, std::vector<std::string> &fields);

Doc make_doc(int doc_id, const std::string &title);
Doc *find_doc(Workspace &workspace, int doc_id);
const Doc *find_doc(const Workspace &workspace, int doc_id);
void put_doc(Workspace &workspace, const Doc &doc);
bool remove_doc(Workspace &workspace, int doc_id);
Doc clone_doc(const Doc &doc);
int write_line(Doc &doc, int pos, const std::string &text);
int delete_line(Doc &doc, int pos);
std::vector<int> doc_ids(const Workspace &workspace);

void record(Workspace &workspace, History &history, int doc_id);
int undo(Workspace &workspace, History &history, int steps);
int history_depth(const History &history);

std::string command_open(Workspace &workspace, History &history, int doc_id, const std::string &title);
std::string command_write(Workspace &workspace, History &history, int doc_id, int pos, const std::string &text);
std::string command_erase(Workspace &workspace, History &history, int doc_id, int pos);
std::string command_replace(Workspace &workspace, History &history, int doc_id, int start, int end, const std::string &needle, const std::string &replacement);

int count_occurrences(const std::string &text, const std::string &needle);
std::pair<std::string, int> replace_all(const std::string &text, const std::string &needle, const std::string &replacement);
SearchResult search_doc(const Doc &doc, const std::string &needle);

void score_parts(const Doc &doc, int &chars, int &words, int &indent, int &empty);
int score_doc(const Doc &doc);
int rank_docs(const Workspace &workspace, int limit, std::vector<RankRow> &rows);

Stats doc_stats(const Doc &doc);
std::string format_stats(const Doc &doc);

std::string dispatch(Workspace &workspace, History &history, const std::string &line);
int run_engine();

#endif
