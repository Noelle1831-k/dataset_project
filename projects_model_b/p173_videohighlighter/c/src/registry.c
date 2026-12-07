#include "common.h"

void reg_init(Registry *registry) {
    registry->videos = NULL;
    registry->video_count = 0;
    registry->video_cap = 0;
}

void reg_free(Registry *registry) {
    int index = 0;
    for (; index < registry->video_count; index += 1) {
        dom_free_video(&registry->videos[index]);
    }
    free(registry->videos);
    registry->videos = NULL;
    registry->video_count = 0;
    registry->video_cap = 0;
}

bool reg_add_video(Registry *registry, Video *video) {
    if (registry->video_count == registry->video_cap) {
        int next_cap = registry->video_cap == 0 ? 4 : registry->video_cap * 2;
        Video *grown = realloc(registry->videos, (size_t)next_cap * sizeof(Video));
        if (grown == NULL) {
            return false;
        }
        registry->videos = grown;
        registry->video_cap = next_cap;
    }
    registry->videos[registry->video_count] = *video;
    registry->video_count += 1;
    video->segments = NULL;
    video->seg_count = 0;
    video->seg_cap = 0;
    return true;
}

bool reg_clone(Registry *dest, const Registry *source) {
    reg_init(dest);
    int index = 0;
    for (; index < source->video_count; index += 1) {
        Video copy;
        dom_clone_video(&copy, &source->videos[index]);
        if (!reg_add_video(dest, &copy)) {
            dom_free_video(&copy);
            reg_free(dest);
            return false;
        }
    }
    return true;
}

Video *reg_find_video(Registry *registry, const char *video_id) {
    int index = 0;
    for (; index < registry->video_count; index += 1) {
        if (strcmp(registry->videos[index].video_id, video_id) == 0) {
            return &registry->videos[index];
        }
    }
    return NULL;
}

const Video *reg_find_video_const(const Registry *registry, const char *video_id) {
    int index = 0;
    for (; index < registry->video_count; index += 1) {
        if (strcmp(registry->videos[index].video_id, video_id) == 0) {
            return &registry->videos[index];
        }
    }
    return NULL;
}

int reg_video_count(const Registry *registry) {
    return registry->video_count;
}

int64_t reg_segment_count(const Registry *registry) {
    int64_t total = 0;
    int index = 0;
    for (; index < registry->video_count; index += 1) {
        total += registry->videos[index].seg_count;
    }
    return total;
}
