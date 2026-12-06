#include "app.h"

static char reply[512];

static int has_story_room(const State *state) {
    for (int i = 0; i < MAX_STORIES; i += 1) {
        if (!state->stories[i].used) {
            return 1;
        }
    }
    return 0;
}

const char *cmd_create(State *state, History *history, int argc, char (*argv)[MAX_TOKEN_LEN]) {
    if (argc != 4) {
        return "ERR ARG";
    }
    const char *story_id = argv[0];
    const char *title = argv[1];
    if (!valid_id(story_id) || !valid_title(title)) {
        return "ERR ARG";
    }
    int low = 0;
    int high = 0;
    if (!parse_int(argv[2], 0, 12, &low) || !parse_int(argv[3], 0, 12, &high)) {
        return "ERR ARG";
    }
    if (low > high) {
        return "ERR ARG";
    }
    if (get_story(state, story_id) != NULL) {
        return "ERR DUP";
    }
    if (!has_story_room(state)) {
        return "ERR CAP";
    }
    push_history(history, state);
    Story *story = store_add_story(state);
    if (story == NULL) {
        return "ERR CAP";
    }
    copy_text(story->id, ID_LEN, story_id);
    copy_text(story->title, TITLE_LEN, title);
    story->age_min = low;
    story->age_max = high;
    snprintf(reply, sizeof(reply), "OK CREATE %s", story_id);
    return reply;
}

const char *cmd_add(State *state, History *history, int argc, char (*argv)[MAX_TOKEN_LEN]) {
    if (argc != 5) {
        return "ERR ARG";
    }
    const char *story_id = argv[0];
    const char *scene_id = argv[1];
    const char *theme = argv[2];
    const char *character = argv[3];
    if (!valid_id(story_id) || !valid_id(scene_id)) {
        return "ERR ARG";
    }
    if (!valid_theme(theme) || !valid_character(character)) {
        return "ERR ARG";
    }
    int words = 0;
    if (!parse_int(argv[4], 1, MAX_WORDS, &words)) {
        return "ERR ARG";
    }
    Story *story = get_story(state, story_id);
    if (story == NULL) {
        return "ERR NOENT";
    }
    if (get_scene(story, scene_id) != NULL) {
        return "ERR DUP";
    }
    if (scene_count(story) >= MAX_STORY_SCENES) {
        return "ERR CAP";
    }
    push_history(history, state);
    Scene *scene = store_add_scene(story);
    if (scene == NULL) {
        return "ERR CAP";
    }
    copy_text(scene->id, ID_LEN, scene_id);
    copy_text(scene->theme, ID_LEN, theme);
    copy_text(scene->character, ID_LEN, character);
    scene->words = words;
    snprintf(reply, sizeof(reply), "OK ADD %s %s", story_id, scene_id);
    return reply;
}

const char *cmd_edit(State *state, History *history, int argc, char (*argv)[MAX_TOKEN_LEN]) {
    if (argc != 3) {
        return "ERR ARG";
    }
    const char *story_id = argv[0];
    const char *scene_id = argv[1];
    if (!valid_id(story_id) || !valid_id(scene_id)) {
        return "ERR ARG";
    }
    int words = 0;
    if (!parse_int(argv[2], 1, MAX_WORDS, &words)) {
        return "ERR ARG";
    }
    Story *story = get_story(state, story_id);
    if (story == NULL) {
        return "ERR NOENT";
    }
    Scene *scene = get_scene(story, scene_id);
    if (scene == NULL) {
        return "ERR NOENT";
    }
    push_history(history, state);
    scene->words = words;
    snprintf(reply, sizeof(reply), "OK EDIT %s %s %d", story_id, scene_id, words);
    return reply;
}

const char *cmd_quiz(State *state, History *history, int argc, char (*argv)[MAX_TOKEN_LEN]) {
    if (argc != 4) {
        return "ERR ARG";
    }
    const char *story_id = argv[0];
    const char *scene_id = argv[1];
    if (!valid_id(story_id) || !valid_id(scene_id)) {
        return "ERR ARG";
    }
    int qcount = 0;
    int difficulty = 0;
    if (!parse_int(argv[2], 1, 10, &qcount) || !parse_int(argv[3], 1, 5, &difficulty)) {
        return "ERR ARG";
    }
    Story *story = get_story(state, story_id);
    if (story == NULL) {
        return "ERR NOENT";
    }
    Scene *scene = get_scene(story, scene_id);
    if (scene == NULL) {
        return "ERR NOENT";
    }
    if (scene->words < 100) {
        return "ERR RULE";
    }
    push_history(history, state);
    scene->qcount = qcount;
    scene->difficulty = difficulty;
    snprintf(reply, sizeof(reply), "OK QUIZ %s %s %d %d", story_id, scene_id, qcount, difficulty);
    return reply;
}

const char *cmd_remove(State *state, History *history, int argc, char (*argv)[MAX_TOKEN_LEN]) {
    if (argc != 2) {
        return "ERR ARG";
    }
    const char *story_id = argv[0];
    const char *scene_id = argv[1];
    if (!valid_id(story_id) || !valid_id(scene_id)) {
        return "ERR ARG";
    }
    Story *story = get_story(state, story_id);
    if (story == NULL) {
        return "ERR NOENT";
    }
    if (get_scene(story, scene_id) == NULL) {
        return "ERR NOENT";
    }
    push_history(history, state);
    drop_scene(story, scene_id);
    snprintf(reply, sizeof(reply), "OK REMOVE %s %s", story_id, scene_id);
    return reply;
}
