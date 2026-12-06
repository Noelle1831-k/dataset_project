#include "app.hpp"

State init_state() {
    State state;
    return state;
}

Story *get_story(State &state, const std::string &story_id) {
    std::map<std::string, Story>::iterator it = state.stories.find(story_id);
    if (it == state.stories.end()) {
        return NULL;
    }
    return &it->second;
}

Scene *get_scene(Story &story, const std::string &scene_id) {
    for (size_t i = 0; i < story.scenes.size(); ++i) {
        if (story.scenes[i].id == scene_id) {
            return &story.scenes[i];
        }
    }
    return NULL;
}

long long scene_count(const Story &story) {
    return static_cast<long long>(story.scenes.size());
}

void insert_story(State &state, const Story &story) {
    state.stories[story.id] = story;
}

void insert_scene(Story &story, const Scene &scene) {
    story.scenes.push_back(scene);
}

void drop_scene(Story &story, const std::string &scene_id) {
    for (size_t i = 0; i < story.scenes.size(); ++i) {
        if (story.scenes[i].id == scene_id) {
            story.scenes.erase(story.scenes.begin() + static_cast<long long>(i));
            return;
        }
    }
}
