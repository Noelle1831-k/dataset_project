#pragma once

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Color {
    std::string ident;
    std::string hex_code;
    std::string role;
    int red = 0;
    int green = 0;
    int blue = 0;
    int lum = 0;
    int score = 0;
};

struct Frame {
    std::string label;
    std::vector<Color> snapshot;
};

std::vector<std::string> lex_split(const std::string &line);
bool lex_decode_int(const std::string &token, i64 low, i64 high, i64 &out);
bool lex_decode_id(const std::string &token, std::string &out);
bool lex_decode_hex(const std::string &token, std::string &out);
bool lex_decode_role(const std::string &token, std::string &out);
bool lex_check_arity(const std::string &command, std::size_t count);

const std::vector<std::string> &palette_roles();
int role_bonus(const std::string &role);
Color dom_build(const std::string &ident, const std::string &hex_code, const std::string &role);
std::string dom_render(const Color &color);

class Repository {
public:
    bool has(const std::string &ident) const;
    Color get(const std::string &ident) const;
    bool add(const Color &color);
    bool replace(const Color &color);
    bool remove(const std::string &ident);
    std::size_t count() const;
    std::vector<std::string> ids() const;
    std::vector<Color> values() const;
    std::map<std::string, int> role_counts() const;
    std::vector<Color> snapshot() const;
    void restore(const std::vector<Color> &snapshot);

private:
    std::unordered_map<std::string, Color> items_;
};

class JournalLog {
public:
    explicit JournalLog(std::size_t limit = 10000);
    void record(const std::string &label, const std::vector<Color> &snapshot);
    std::size_t available() const;
    int rewind(int steps, Repository &repo);
    std::vector<std::string> labels() const;

private:
    std::vector<Frame> frames_;
    std::size_t limit_;
};

class OperationEngine {
public:
    OperationEngine(Repository &repo, JournalLog &journal);
    std::vector<std::string> define(const std::vector<std::string> &args);
    std::vector<std::string> update(const std::vector<std::string> &args);
    std::vector<std::string> remove(const std::vector<std::string> &args);
    std::vector<std::string> rollback(const std::vector<std::string> &args);

private:
    Repository &repo_;
    JournalLog &journal_;
};

std::vector<Color> srch_filter(const std::vector<Color> &colors, const std::string &role,
                               int low, int high);
std::vector<Color> srch_leaderboard(const std::vector<Color> &colors, int limit);
std::vector<std::string> met_report(const std::vector<Color> &colors);
}  // namespace engine
