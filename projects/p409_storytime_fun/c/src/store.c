#include "app.h"

void state_init(State *state) {
    memset(state, 0, sizeof(State));
}

Story *get_story(State *state, const char *story_id) {
    for (int i = 0; i < MAX_STORIES; i += 1) {
        Story *story = &state->stories[i];
        if (story->used && strcmp(story->id, story_id) == 0) {
            return story;
        }
    }
    return NULL;
}

Scene *get_scene(Story *story, const char *scene_id) {
    for (int i = 0; i < story->scene_count; i += 1) {
        if (strcmp(story->scenes[i].id, scene_id) == 0) {
            return &story->scenes[i];
        }
    }
    return NULL;
}

int scene_count(const Story *story) {
    return story->scene_count;
}

Story *store_add_story(State *state) {
    for (int i = 0; i < MAX_STORIES; i += 1) {
        if (!state->stories[i].used) {
            memset(&state->stories[i], 0, sizeof(Story));
            state->stories[i].used = 1;
            return &state->stories[i];
        }
    }
    return NULL;
}

Scene *store_add_scene(Story *story) {
    if (story->scene_count >= MAX_STORY_SCENES) {
        return NULL;
    }
    Scene *scene = &story->scenes[story->scene_count];
    memset(scene, 0, sizeof(Scene));
    story->scene_count += 1;
    return scene;
}

void drop_scene(Story *story, const char *scene_id) {
    for (int i = 0; i < story->scene_count; i += 1) {
        if (strcmp(story->scenes[i].id, scene_id) == 0) {
            for (int j = i; j + 1 < story->scene_count; j += 1) {
                story->scenes[j] = story->scenes[j + 1];
            }
            story->scene_count -= 1;
            return;
        }
    }
}
