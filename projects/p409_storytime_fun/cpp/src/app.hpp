#pragma once

#include <cstdio>
#include <iostream>
#include <cstdlib>
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

struct Scene {
    std::string id;
    std::string theme;
    std::string character;
    long long words;
    long long qcount;
    long long difficulty;
};

struct Story {
    std::string id;
    std::string title;
    long long age_min;
    long long age_max;
    std::vector<Scene> scenes;
};

struct State {
    std::map<std::string, Story> stories;
};

struct History {
    std::vector<State> stack;
};

struct RankRow {
    std::string id;
    long long score;
    long long words;
};

struct FindRow {
    std::string story;
    std::string scene;
    long long words;
};

const int MAX_SCENES = 12;
const int MAX_HISTORY = 50;
const long long MAX_WORDS = 5000;

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &tok, long long lo, long long hi, long long &out);
bool valid_id(const std::string &tok);
bool valid_title(const std::string &tok);
bool valid_theme(const std::string &tok);
bool valid_character(const std::string &tok);
bool theme_weight(const std::string &theme, long long &weight);
bool char_weight(const std::string &character, long long &weight);

State init_state();
Story *get_story(State &state, const std::string &story_id);
Scene *get_scene(Story &story, const std::string &scene_id);
long long scene_count(const Story &story);
void insert_story(State &state, const Story &story);
void insert_scene(Story &story, const Scene &scene);
void drop_scene(Story &story, const std::string &scene_id);

void trim_history(History &history);
void push_history(History &history, const State &state);
bool history_empty(const History &history);
long long undo_history(History &history, State &state);
long long history_depth(const History &history);

std::string cmd_create(State &state, History &history, const std::vector<std::string> &args);
std::string cmd_add(State &state, History &history, const std::vector<std::string> &args);
std::string cmd_edit(State &state, History &history, const std::vector<std::string> &args);
std::string cmd_quiz(State &state, History &history, const std::vector<std::string> &args);
std::string cmd_remove(State &state, History &history, const std::vector<std::string> &args);

std::vector<long long> scene_words(const Story &story);
long long total_words(const Story &story);
long long quiz_points(const Story &story);
long long theme_points(const Story &story);
std::vector<FindRow> find_scenes(const State &state, const std::string &theme, long long min_words);

long long readiness(const Story &story);
std::vector<RankRow> rank_stories(const State &state, long long limit);

long long word_median(const std::vector<long long> &words);
std::string stats_line(const Story &story);

std::string dispatch(State &state, History &history, const std::vector<std::string> &tokens);
int main(void);
