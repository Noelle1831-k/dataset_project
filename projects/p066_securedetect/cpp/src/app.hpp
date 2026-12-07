#ifndef SECUREDETECT_APP_HPP
#define SECUREDETECT_APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

const int STORE_CAPACITY = 500;

struct Alert {
    std::string aid;
    std::string atype;
    int severity;
    std::string src;
    int score;
    std::string status;
};

struct Store {
    std::vector<Alert> items;
};

struct HistoryEntry {
    std::string action;
    std::string aid;
    Alert saved;
    int old_severity;
    int old_score;
};

struct History {
    std::vector<HistoryEntry> actions;
    std::vector<std::pair<std::string, std::string>> events;
};

void tokenize(const std::string &line, std::vector<std::string> &out);
bool parse_int(const std::string &tok, int &value);
bool valid_id(const std::string &tok);
bool valid_type(const std::string &tok);
bool severity_in_range(int value);
bool score_in_range(int value);

int store_find(const Store &store, const std::string &aid);
bool store_put(Store &store, const Alert &alert);
bool store_remove(Store &store, const std::string &aid);
int store_size(const Store &store);
bool store_is_full(const Store &store);
std::vector<Alert> store_sorted(const Store &store);
std::vector<Alert> store_active(const Store &store);

void history_record(History &history, const std::string &action,
                    const std::string &aid, const Alert &saved,
                    int old_severity, int old_score);
bool history_undo(History &history, Store &store, std::string &action,
                  std::string &aid);
std::vector<std::string> history_log(const History &history);

std::string alert_line(const Alert &alert);
std::vector<std::string> apply_show(Store &store,
                                    const std::vector<std::string> &args);
std::vector<std::string> apply_query(Store &store,
                                     const std::vector<std::string> &args);
std::vector<std::string> apply_top(Store &store,
                                   const std::vector<std::string> &args);
std::string stats_line(const Store &store);

std::vector<std::string> apply_add(Store &store, History &history,
                                   const std::vector<std::string> &args);
std::vector<std::string> apply_update(Store &store, History &history,
                                      const std::vector<std::string> &args);
std::vector<std::string> apply_mitigate(Store &store, History &history,
                                        const std::vector<std::string> &args);
std::vector<std::string> apply_delete(Store &store, History &history,
                                      const std::vector<std::string> &args);

std::vector<std::string> dispatch(Store &store, History &history,
                                  const std::vector<std::string> &tokens);
void run();

#endif
