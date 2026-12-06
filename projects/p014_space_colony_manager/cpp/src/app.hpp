#ifndef SPACE_COLONY_APP_HPP
#define SPACE_COLONY_APP_HPP

#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace scm {

const int MAX_STRUCTURES = 12;
const int MAX_LEVEL = 5;
const int MAX_HISTORY = 64;

struct Structure {
    int id;
    std::string kind;
    int level;
};

struct Colony {
    std::string planet;
    long long turn;
    long long credits;
    long long alloys;
    long long energy;
    long long science;
    long long food;
    int pop;
    int next_id;
    std::vector<Structure> structures;

    Colony();
    Colony(const std::string &planet_name, long long start_credits, long long start_alloys);
    int capacity() const;
    int total_levels() const;
};

std::vector<std::string> split_words(const std::string &line);
std::string uppercase(const std::string &text);
bool parse_integer(const std::string &token, long long low, long long high, long long &out);
std::string valid_planet(const std::string &token);
std::string valid_type(const std::string &token);
bool require_args(const std::vector<std::string> &args, std::size_t count);

Structure *lookup_structure(Colony &colony, int id);

void push_snapshot(std::vector<Colony> &stack, const Colony &colony);
bool restore_snapshot(std::vector<Colony> &stack, Colony &out);
void clear_history(std::vector<Colony> &stack);
std::size_t history_depth(const std::vector<Colony> &stack);
std::string undo_result(const Colony &colony, const std::vector<Colony> &stack);

std::string build_structure(Colony &colony, const std::string &kind, std::vector<Colony> &stack);
std::string upgrade_structure(Colony &colony, int id, std::vector<Colony> &stack);
std::string demolish_structure(Colony &colony, int id, std::vector<Colony> &stack);
std::string advance_colony(Colony &colony, int ticks, std::vector<Colony> &stack);

std::vector<Structure> filter_structures(const Colony &colony, const std::string &kind);
std::map<std::string, int> type_counts(const Colony &colony);
std::pair<int, int> level_extremes(const std::vector<Structure> &items);
int level_total(const std::vector<Structure> &items);

long long structure_output(const Colony &colony, const Structure &item);
std::vector<Structure> rank_structures(const Colony &colony, const std::string &kind);

std::string render_report(const Colony &colony, const std::string &kind);

}

#endif
