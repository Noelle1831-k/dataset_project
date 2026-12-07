#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct ParseError : public std::exception {
    std::string code;
    explicit ParseError(const std::string &value) : code(value) {}
    const char *what() const noexcept override { return code.c_str(); }
};

struct Condition {
    std::string cond_id;
    std::string name;
    int severity;
    int cost;
    std::vector<std::string> symptoms;
    Condition();
    Condition(const std::string &id, const std::string &label, int sev, int cents,
              const std::vector<std::string> &syms);
    Condition clone() const;
    std::string csv() const;
};

struct CaseMatch {
    std::string cond_id;
    int score;
    CaseMatch(const std::string &id, int value);
};

struct CaseRecord {
    std::string case_id;
    std::string patient;
    std::vector<std::string> symptoms;
    std::vector<CaseMatch> matches;
    CaseRecord(const std::string &id, const std::string &who,
               const std::vector<std::string> &syms,
               const std::vector<CaseMatch> &found);
};

struct Action {
    int seq;
    std::string kind;
    std::string entity;
    bool has_before;
    Condition before;
    Action();
};

struct Store {
    std::map<std::string, Condition> conditions;
    std::vector<CaseRecord> cases;
    int case_counter;
    Store();
    bool has_condition(const std::string &cond_id) const;
    const Condition *get_condition(const std::string &cond_id) const;
    void put_condition(const Condition &condition);
    bool delete_condition(const std::string &cond_id);
    std::string next_case_id();
    void add_case(const CaseRecord &item);
    bool remove_case(const std::string &case_id);
};

struct History {
    std::vector<Action> actions;
    int next_seq;
    History();
    void record(const std::string &kind, const std::string &entity,
                const Condition *before = nullptr);
    bool undo(Store &store, Action &out);
    std::vector<Action> recent(int limit) const;
};

struct Ranked {
    const Condition *condition;
    int match;
    Ranked(const Condition *item, int score);
};

int parse_int(const std::string &text, int low, int high);
std::string parse_word(const std::string &text);
std::vector<std::string> parse_csv(const std::string &text);
int parse_severity(const std::string &text);
int parse_cost(const std::string &text);
std::string parse_case_id(const std::string &text);

Condition condition_from_args(const std::vector<std::string> &args);
std::vector<std::string> add_condition(Store &store, History &history,
                                       const std::vector<std::string> &args);
std::vector<std::string> update_condition(Store &store, History &history,
                                          const std::vector<std::string> &args);
std::vector<std::string> delete_condition(Store &store, History &history,
                                          const std::vector<std::string> &args);
std::vector<std::string> analyze(Store &store, History &history,
                                 const std::vector<std::string> &args);

void selected_conditions(const Store &store,
                         const std::vector<std::string> &args,
                         std::vector<const Condition *> &out);
std::vector<std::string> list_conditions(const Store &store,
                                         const std::vector<std::string> &args);

int overlap_count(const std::vector<std::string> &left,
                  const std::vector<std::string> &right);
void score_sets(const std::vector<std::string> &case_symptoms,
                const std::vector<std::string> &condition_symptoms,
                int &overlap, int &basis_points);
std::vector<Ranked> rank_conditions(const Store &store,
                                    const std::vector<std::string> &symptoms);

std::string top_match_condition(const std::vector<CaseRecord> &cases);
std::string global_stats(const Store &store);
std::string patient_stats(const Store &store, const std::string &patient);

std::vector<std::string> dispatch(Store &store, History &history,
                                  const std::string &command,
                                  const std::vector<std::string> &args);

#endif
