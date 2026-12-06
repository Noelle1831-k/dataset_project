#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct Record {
    std::string id;
    std::string culture;
    std::string form;
    std::string title;
    int duration;
    int rating;
};

struct Store {
    std::vector<Record> records;
};

struct Action {
    std::string op;
    bool has_before;
    Record before;
    bool has_after;
    Record after;
};

struct History {
    std::vector<Action> actions;
};

struct Filters {
    bool has_culture;
    std::string culture;
    bool has_form;
    std::string form;
    bool has_maxdur;
    int maxdur;
    bool has_minrating;
    int minrating;
};

struct Stats {
    int count;
    int total;
    int avg;
    int median;
    int cultures;
    std::string top;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_uint(const std::string &text, int &value);
bool valid_token(const std::string &text, std::size_t limit);
bool valid_id(const std::string &text);
bool valid_name(const std::string &text);
bool valid_title(const std::string &text);
bool valid_form(const std::string &text);
int field_index(const std::string &text);
bool split_filter(const std::string &token, std::string &key, std::string &value);

Record *store_find(Store &store, const std::string &ident);
bool store_add(Store &store, const Record &record);
bool store_remove(Store &store, const std::string &ident);
bool store_replace(Store &store, const Record &record);

void history_record(History &history, const std::string &op, const Record *before, const Record *after);
bool history_undo(History &history, Store &store, std::string &op, std::string &ident);

std::string mutation_add(Store &store, History &history, const std::vector<std::string> &args);
std::string mutation_update(Store &store, History &history, const std::vector<std::string> &args, std::string &normalized);
std::string mutation_remove(Store &store, History &history, const std::vector<std::string> &args);

std::string query_parse(const std::vector<std::string> &args, Filters &filters);
bool query_matches(const Record &record, const Filters &filters);
std::vector<Record> query_list(const Store &store, const Filters &filters);
std::vector<std::string> query_format(const std::vector<Record> &records);

std::string ranking_parse(const std::vector<std::string> &args, std::string &form, int &count);
std::vector<Record> ranking_list(const Store &store, const std::string &form, int count);
std::vector<std::string> ranking_format(const std::vector<Record> &records);

Stats analytics_compute(const Store &store);
std::string analytics_line(const Store &store);

std::vector<std::string> app_dispatch(const std::vector<std::string> &tokens, Store &store, History &history);
