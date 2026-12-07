#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_SCALES = 64;
const int MAX_DEGREES = 12;
const int MAX_HISTORY = 16;
const int INT_LIMIT = 1000000;
const int INT_CHARS = 12;

struct Scale {
    std::string id;
    int root;
    int lo;
    int hi;
    std::vector<int> degrees;
};

struct State {
    std::vector<Scale> scales;
};

struct History {
    std::vector<std::vector<Scale> > stack;
    void push(const State &state);
    bool undo(State &state);
    int depth() const;
    void clear();
};

struct Request {
    std::vector<std::string> tokens;
    std::string error;
    bool arity(std::size_t expected);
    std::string ident(std::size_t index);
    bool integer(std::size_t index, int &value);
    bool ranged(std::size_t index, int low, int high, int &value);
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, int &value);
bool valid_id(const std::string &token);
std::string failure(const Request &req);

Scale *find_scale(State &state, const std::string &id);
void insert_scale(State &state, const Scale &scale);
int scale_span(const Scale &scale);
void sort_degrees(Scale &scale);

std::string mut_create(State &state, History &hist, Request &req);
std::string mut_add(State &state, History &hist, Request &req);
std::string mut_set(State &state, History &hist, Request &req);
std::string mut_delete(State &state, History &hist, Request &req);
std::string mut_range(State &state, History &hist, Request &req);

std::string undo_command(State &state, History &hist, Request &req);

std::string show_scale(State &state, Request &req);
std::string list_scales(State &state, Request &req);

std::string top_scales(State &state, Request &req);
bool rank_less(const Scale &left, const Scale &right);

std::string stats_report(State &state, Request &req);

std::string dispatch(State &state, History &hist, Request &req, const std::string &command);

#endif
