#include "app.hpp"

std::string cmd_create(State &state, History &history, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARG";
    }
    const std::string &story_id = args[0];
    const std::string &title = args[1];
    if (!valid_id(story_id) || !valid_title(title)) {
        return "ERR ARG";
    }
    long long low = 0;
    long long high = 0;
    if (!parse_int(args[2], 0, 12, low) || !parse_int(args[3], 0, 12, high)) {
        return "ERR ARG";
    }
    if (low > high) {
        return "ERR ARG";
    }
    if (get_story(state, story_id) != NULL) {
        return "ERR DUP";
    }
    push_history(history, state);
    Story story;
    story.id = story_id;
    story.title = title;
    story.age_min = low;
    story.age_max = high;
    insert_story(state, story);
    return "OK CREATE " + story_id;
}

std::string cmd_add(State &state, History &history, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR ARG";
    }
    const std::string &story_id = args[0];
    const std::string &scene_id = args[1];
    const std::string &theme = args[2];
    const std::string &character = args[3];
    if (!valid_id(story_id) || !valid_id(scene_id)) {
        return "ERR ARG";
    }
    if (!valid_theme(theme) || !valid_character(character)) {
        return "ERR ARG";
    }
    long long words = 0;
    if (!parse_int(args[4], 1, MAX_WORDS, words)) {
        return "ERR ARG";
    }
    Story *story = get_story(state, story_id);
    if (story == NULL) {
        return "ERR NOENT";
    }
    if (get_scene(*story, scene_id) != NULL) {
        return "ERR DUP";
    }
    if (scene_count(*story) >= MAX_SCENES) {
        return "ERR CAP";
    }
    push_history(history, state);
    Scene scene;
    scene.id = scene_id;
    scene.theme = theme;
    scene.character = character;
    scene.words = words;
    scene.qcount = 0;
    scene.difficulty = 0;
    insert_scene(*story, scene);
    return "OK ADD " + story_id + " " + scene_id;
}

std::string cmd_edit(State &state, History &history, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR ARG";
    }
    const std::string &story_id = args[0];
    const std::string &scene_id = args[1];
    if (!valid_id(story_id) || !valid_id(scene_id)) {
        return "ERR ARG";
    }
    long long words = 0;
    if (!parse_int(args[2], 1, MAX_WORDS, words)) {
        return "ERR ARG";
    }
    Story *story = get_story(state, story_id);
    if (story == NULL) {
        return "ERR NOENT";
    }
    Scene *scene = get_scene(*story, scene_id);
    if (scene == NULL) {
        return "ERR NOENT";
    }
    push_history(history, state);
    scene->words = words;
    return "OK EDIT " + story_id + " " + scene_id + " " + std::to_string(words);
}

std::string cmd_quiz(State &state, History &history, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARG";
    }
    const std::string &story_id = args[0];
    const std::string &scene_id = args[1];
    if (!valid_id(story_id) || !valid_id(scene_id)) {
        return "ERR ARG";
    }
    long long qcount = 0;
    long long difficulty = 0;
    if (!parse_int(args[2], 1, 10, qcount) || !parse_int(args[3], 1, 5, difficulty)) {
        return "ERR ARG";
    }
    Story *story = get_story(state, story_id);
    if (story == NULL) {
        return "ERR NOENT";
    }
    Scene *scene = get_scene(*story, scene_id);
    if (scene == NULL) {
        return "ERR NOENT";
    }
    if (scene->words < 100) {
        return "ERR RULE";
    }
    push_history(history, state);
    scene->qcount = qcount;
    scene->difficulty = difficulty;
    return "OK QUIZ " + story_id + " " + scene_id + " " + std::to_string(qcount) + " " + std::to_string(difficulty);
}

std::string cmd_remove(State &state, History &history, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARG";
    }
    const std::string &story_id = args[0];
    const std::string &scene_id = args[1];
    if (!valid_id(story_id) || !valid_id(scene_id)) {
        return "ERR ARG";
    }
    Story *story = get_story(state, story_id);
    if (story == NULL) {
        return "ERR NOENT";
    }
    if (get_scene(*story, scene_id) == NULL) {
        return "ERR NOENT";
    }
    push_history(history, state);
    drop_scene(*story, scene_id);
    return "OK REMOVE " + story_id + " " + scene_id;
}
