#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Asset {
    std::string kind;
    std::string color;
    int w;
    int h;
};

struct Deco {
    std::string asset;
    int x;
    int y;
    int scale;
};

struct DecoRecord {
    std::string id;
    std::string asset;
    std::string kind;
    std::string color;
    int x;
    int y;
    int scale;
    int area;
};

struct Command {
    std::string name;
    std::vector<std::string> words;
    std::vector<int> nums;
};

struct Snapshot {
    std::map<std::string, Asset> assets;
    std::map<std::string, Deco> decos;
};

struct Store {
    std::map<std::string, Asset> assets;
    std::map<std::string, Deco> decos;

    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
    int add_asset(const std::string &id, const std::string &kind, int w, int h, const std::string &color);
    int add_deco(const std::string &id, const std::string &asset_id, int x, int y, int scale);
    void move_deco(const std::string &id, int x, int y);
    int scale_deco(const std::string &id, int scale);
    void delete_deco(const std::string &id);
    std::vector<std::string> deco_ids() const;
    DecoRecord record(const std::string &id) const;
    std::vector<DecoRecord> all_records() const;
};

struct History {
    std::vector<Snapshot> stack;
    std::size_t limit;

    explicit History(std::size_t cap = 2000);
    void remember(const Store &store);
    std::size_t depth() const;
    bool undo(Store &store, int count);
    void clear();
};

bool is_ident(const std::string &text);
bool is_color(const std::string &text);
bool is_kind(const std::string &text);
bool parse_int_bounded(const std::string &text, int low, int high, int &value);
std::vector<std::string> tokenize(const std::string &line);
bool parse_mutation(const std::vector<std::string> &fields, Command &out, std::string &error);

int footprint_width(const Asset &asset, const Deco &deco);
int footprint_height(const Asset &asset, const Deco &deco);
int deco_area(const Asset &asset, const Deco &deco);
bool intersects(const Asset &asset, const Deco &deco, int x1, int y1, int x2, int y2);

std::string apply_command(Store &store, History &history, const Command &command);
std::string format_record(const DecoRecord &record);
std::vector<std::string> listing(const std::vector<DecoRecord> &records);
std::vector<std::string> run_query(const Store &store, const Command &command);
std::vector<std::string> run_top(const Store &store, int limit, const std::string &kind);
std::vector<std::string> run_hist(const Store &store, const std::string &field);
std::vector<std::string> run_stats(const Store &store);
std::vector<std::string> dispatch(Store &store, History &history, const std::vector<std::string> &fields);
int run_stream();

#endif
