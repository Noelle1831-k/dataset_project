#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct Event {
    std::string eid;
    std::string src;
    int sev;
    int conf;
    int count;
    std::vector<std::string> tags;

    Event();
    Event(const std::string &id, const std::string &source, int severity, int confidence);
    Event copy() const;
    int bump();
};

struct Store {
    std::vector<Event> events;
    int limit;

    Store();
    Event *get(const std::string &eid);
    void add(const Event &ev);
    bool remove(const std::string &eid);
    int total() const;
};

struct History {
    std::vector<std::vector<Event> > items;
    int cap;

    History();
    bool has_history() const;
    int push(const Store &store);
    int pop(Store &store);
};

struct App {
    Store store;
    History history;
};

struct RankRow {
    int score;
    std::string eid;
};

struct Stats {
    int n;
    int avg;
    int high;
    int low;
    int uniq;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_integer(const std::string &text, int &out);
bool parse_range(const std::string &text, int low, int high, int &out);
bool valid_id(const std::string &text);
bool valid_tag(const std::string &text);
bool parse_sev_conf(const std::string &sev_text, const std::string &conf_text,
                    int &sev, int &conf);

std::vector<Event *> query_collect(Store &store);
std::vector<Event *> query_by_severity(Store &store, int min_sev);
std::vector<Event *> query_by_source(Store &store, const std::string &src);
std::vector<std::string> query_source_names(const std::vector<Event *> &events);

int base_weight(int sev);
std::map<std::string, int> src_counts(const std::vector<Event *> &events);
int risk_hundredths(const Event &ev, const std::map<std::string, int> &counts);
std::string level_of(int score);
std::string fmt_hundredths(int score);
Stats aggregate(const std::vector<Event *> &events);

bool rank_compare(const RankRow &a, const RankRow &b);
std::vector<RankRow> rank_rows(Store &store, int min_sev);
std::vector<RankRow> top_k(std::vector<RankRow> rows, int limit);

std::string do_add(Store &store, const std::vector<std::string> &parts);
std::string do_del(Store &store, History &history, const std::vector<std::string> &parts);
std::string do_update(Store &store, History &history, const std::vector<std::string> &parts);
std::string do_tag(Store &store, const std::vector<std::string> &parts);
std::string do_batch(Store &store, History &history, const std::vector<std::string> &parts);

std::string run_command(App &app, const std::string &line);
void run_loop();

#endif
