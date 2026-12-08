#include "common.h"

void reg_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

void reg_free(Registry *reg) {
    for (int index = 0; index < reg->count; ++index) {
        dom_free_video(&reg->videos[index]);
    }
    free(reg->videos);
    memset(reg, 0, sizeof(*reg));
}

const char *reg_add(Registry *reg, const char *vid, int64_t dur_ms, const char *lang) {
    if (reg_get(reg, vid) != NULL) return "EXISTS";
    int next_cap = reg->cap;
    if (reg->count == reg->cap) {
        next_cap = reg->cap == 0 ? 16 : reg->cap * 2;
        Video *grown = (Video *)realloc(reg->videos, sizeof(Video) * (size_t)next_cap);
        if (grown == NULL) return "STATE";
        reg->videos = grown;
        reg->cap = next_cap;
    }
    dom_init_video(&reg->videos[reg->count], vid, dur_ms, lang);
    reg->count++;
    reg->mutations++;
    return NULL;
}

Video *reg_get(Registry *reg, const char *vid) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->videos[index].vid, vid) == 0) return &reg->videos[index];
    }
    return NULL;
}

int reg_remove(Registry *reg, const char *vid) {
    for (int index = 0; index < reg->count; ++index) {
        if (strcmp(reg->videos[index].vid, vid) == 0) {
            dom_free_video(&reg->videos[index]);
            for (int next = index + 1; next < reg->count; ++next) {
                reg->videos[next - 1] = reg->videos[next];
            }
            reg->count--;
            memset(&reg->videos[reg->count], 0, sizeof(Video));
            reg->mutations++;
            return 1;
        }
    }
    return 0;
}

int64_t reg_cue_count(const Registry *reg) {
    int64_t total = 0;
    for (int index = 0; index < reg->count; ++index) {
        total += reg->videos[index].cue_count;
    }
    return total;
}
