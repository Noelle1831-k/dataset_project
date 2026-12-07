#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <map>
#include <string>
#include <vector>

struct Piece {
    std::string pid;
    int trow = 0;
    int tcol = 0;
    int base = 0;
    int rot = 0;
    int tone = 0;
    int pr = -1;
    int pc = -1;
};

struct Entry {
    std::string kind;
    std::string pid;
    int pr = 0;
    int pc = 0;
    int rot = 0;
    Piece snap;
    bool has_snap = false;
};

struct Store {
    int rows = 0;
    int cols = 0;
    bool initialized = false;
    std::map<std::string, Piece> pieces;
    std::map<int, std::string> slots;
    std::vector<Entry> history;

    void reset();
    int capacity() const;
    int slot_key(int row, int col) const;
    std::string occupant(int row, int col) const;
    bool is_free(int row, int col) const;
    bool in_bounds(int row, int col) const;
    void attach(const Piece &piece);
    Piece detach(const std::string &pid, bool &found);
    void place_at(Piece &piece, int row, int col);
    void unplace(Piece &piece);
    void restore_piece(const Piece &snap);
};

std::vector<std::string> split_line(const std::string &line);
bool is_ident(const std::string &text);
bool parse_int(const std::string &text, long long &out);

void record(Store &store, const Entry &entry);
std::vector<std::string> cmd_undo(Store &store, const std::vector<std::string> &tokens);

std::vector<std::string> cmd_init(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_add(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_place(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_turn(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_remove(Store &store, const std::vector<std::string> &tokens);

int compute_fit(const Store &store, const Piece &piece);
std::vector<std::string> cmd_fit(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_rank(Store &store, const std::vector<std::string> &tokens);

std::vector<std::string> cmd_list(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_query(Store &store, const std::vector<std::string> &tokens);

std::vector<std::string> cmd_eval(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> cmd_stats(Store &store, const std::vector<std::string> &tokens);

std::vector<std::string> dispatch_command(Store &store, const std::vector<std::string> &tokens);

#endif
