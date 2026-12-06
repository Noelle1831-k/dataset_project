#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>

struct Note {
    int id;
    std::string title;
    std::string tag;
    int score;
    std::vector<int> nbrs;

    Note(int note_id, const std::string &note_title, const std::string &note_tag, int note_score)
        : id(note_id), title(note_title), tag(note_tag), score(note_score), nbrs() {}
};

struct Action {
    std::string kind;
    int id;
    std::string title;
    std::string tag;
    int score;
    int a;
    int b;
    std::vector<int> neighbors;

    Action(const std::string &action_kind, int note_id = 0, const std::string &old_title = "",
           const std::string &old_tag = "", int old_score = 0, int first = 0, int second = 0);
};

class Store {
public:
    std::vector<Note> notes;
    int link_count;

    Store();
    Note *find(int note_id);
    int size() const;
    bool add_note(int note_id, const std::string &title, const std::string &tag, int score);
    std::vector<int> remove_note(int note_id);
    bool has_link(int first, int second);
    bool add_link(int first, int second);
    bool remove_link(int first, int second);
    int degree(int note_id);
    std::vector<Note *> all_notes();
};

class History {
public:
    std::vector<Action> items;

    History();
    void push(const Action &action);
    bool pop(Action &out);
    bool empty() const;
};

std::vector<std::string> split_tokens(const std::string &line);
bool parse_strict_int(const std::string &token, long long &value);
bool parse_id(const std::string &token, int &value);
bool parse_score(const std::string &token, int &value);
bool parse_positive(const std::string &token, int &value);
bool valid_text(const std::string &token);
bool parse_note_fields(const std::vector<std::string> &tokens, int &id, std::string &title,
                       std::string &tag, int &score, std::string &error);

std::string add_note(Store &store, History &history, int id, const std::string &title,
                     const std::string &tag, int score);
std::string update_note(Store &store, History &history, int id, const std::string &title,
                        const std::string &tag, int score);
std::string delete_note(Store &store, History &history, int id);
std::string link_notes(Store &store, History &history, int first, int second);
std::string unlink_notes(Store &store, History &history, int first, int second);
std::string undo(Store &store, History &history);

std::vector<Note *> sort_notes(const std::vector<Note *> &notes);
std::vector<Note *> top_k(const std::vector<Note *> &notes, int limit);
bool note_less(const Note *left, const Note *right);

std::vector<std::string> note_lines(Store &store, int id);
std::vector<std::string> list_tag(Store &store, const std::string &tag);
std::vector<std::string> top_notes(Store &store, int limit);
std::vector<std::string> path_lines(Store &store, int first, int second);
std::vector<std::string> suggest_lines(Store &store, int id, int limit);
std::vector<std::string> stats_lines(Store &store);

int component_count(Store &store);
int truncated_mean(int total, int count);
long long density_ppm(int note_count, int link_count);
std::string stats_line(Store &store);

#endif
