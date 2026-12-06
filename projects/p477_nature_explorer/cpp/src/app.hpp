#pragma once

#include <string>
#include <vector>

struct Entity {
    int id;
    std::string kind;
    std::string habitat;
    int rarity;
    int count;
    std::string name;
};

struct Store {
    std::vector<Entity> items;
    int next_id;
};

struct Action {
    std::string kind;
    int index;
    Entity entity;
};

struct History {
    std::vector<Action> stack;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_integer(const std::string &text, long long &value);
bool parse_id(const std::string &text, int &value);
bool parse_threshold(const std::string &text, int &value);
bool valid_name(const std::string &text);
bool is_kind(const std::string &text);
bool is_habitat(const std::string &text);
bool is_field(const std::string &text);

int find_index(const Store &store, int ident);
Entity *find_entity(Store &store, int ident);
Entity *add_entity(Store &store, const std::string &kind,
                   const std::string &habitat, int rarity, int count,
                   const std::string &name);
bool remove_index(Store &store, int index, Entity &removed);
void insert_index(Store &store, int index, const Entity &entity);
void replace_index(Store &store, int index, const Entity &entity);

void record_add(History &history, int ident);
void record_update(History &history, int index, const Entity &before);
void record_delete(History &history, int index, const Entity &before);
bool undo_last(History &history, Store &store, std::string &kind);

void cmd_add(Store &store, History &history,
             const std::vector<std::string> &args);
void cmd_update(Store &store, History &history,
                const std::vector<std::string> &args);
void cmd_delete(Store &store, History &history,
                const std::vector<std::string> &args);
void cmd_list(const Store &store, const std::vector<std::string> &args);
void cmd_rank(const Store &store, const std::vector<std::string> &args);
void cmd_stats(const Store &store, const std::vector<std::string> &args);
int run_protocol();
