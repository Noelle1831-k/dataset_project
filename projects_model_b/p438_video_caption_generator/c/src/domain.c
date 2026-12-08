#include "common.h"

void dom_init_video(Video *video, const char *vid, int64_t dur_ms, const char *lang) {
    memset(video, 0, sizeof(*video));
    snprintf(video->vid, sizeof(video->vid), "%s", vid);
    snprintf(video->lang, sizeof(video->lang), "%s", lang);
    video->dur_ms = dur_ms;
}

void dom_free_video(Video *video) {
    free(video->cues);
    video->cues = NULL;
    video->cue_count = 0;
    video->cue_cap = 0;
}

Cue dom_make_cue(int64_t start_ms, int64_t dur_ms, const char *text) {
    Cue cue;
    memset(&cue, 0, sizeof(cue));
    cue.start_ms = start_ms;
    cue.dur_ms = dur_ms;
    snprintf(cue.text, sizeof(cue.text), "%s", text);
    return cue;
}

int dom_fits(const Video *video, const Cue *cue) {
    return cue->start_ms >= 0 && cue->dur_ms > 0 &&
           cue->start_ms + cue->dur_ms <= video->dur_ms;
}

const char *dom_install_cue(Video *video, const Cue *cue) {
    for (int index = 0; index < video->cue_count; ++index) {
        const Cue *other = &video->cues[index];
        if (cue->start_ms == other->start_ms) return "EXISTS";
        if (cue->start_ms < other->start_ms + other->dur_ms &&
            other->start_ms < cue->start_ms + cue->dur_ms) return "OVERLAP";
    }
    if (video->cue_count == video->cue_cap) {
        int next_cap = video->cue_cap == 0 ? 4 : video->cue_cap * 2;
        Cue *grown = (Cue *)realloc(video->cues, sizeof(Cue) * (size_t)next_cap);
        if (grown == NULL) return "STATE";
        video->cues = grown;
        video->cue_cap = next_cap;
    }
    int position = video->cue_count;
    while (position > 0 && video->cues[position - 1].start_ms > cue->start_ms) {
        video->cues[position] = video->cues[position - 1];
        position--;
    }
    video->cues[position] = *cue;
    video->cue_count++;
    return NULL;
}

int dom_remove_cue(Video *video, int64_t start_ms, Cue *removed) {
    for (int index = 0; index < video->cue_count; ++index) {
        if (video->cues[index].start_ms == start_ms) {
            *removed = video->cues[index];
            for (int next = index + 1; next < video->cue_count; ++next) {
                video->cues[next - 1] = video->cues[next];
            }
            video->cue_count--;
            return 1;
        }
    }
    return 0;
}

Cue *dom_cue_at(Video *video, int64_t start_ms) {
    for (int index = 0; index < video->cue_count; ++index) {
        if (video->cues[index].start_ms == start_ms) return &video->cues[index];
    }
    return NULL;
}

int64_t dom_coverage_bp(const Video *video) {
    int64_t covered = 0;
    for (int index = 0; index < video->cue_count; ++index) {
        covered += video->cues[index].dur_ms;
    }
    return covered * 10000LL / video->dur_ms;
}

int64_t dom_chars(const Video *video) {
    int64_t total = 0;
    for (int index = 0; index < video->cue_count; ++index) {
        total += (int64_t)strlen(video->cues[index].text);
    }
    return total;
}

int64_t dom_gaps(const Video *video) {
    if (video->cue_count == 0) return 0;
    int64_t count = 0;
    int64_t cursor = 0;
    for (int index = 0; index < video->cue_count; ++index) {
        const Cue *cue = &video->cues[index];
        if (cue->start_ms > cursor) count++;
        cursor = cue->start_ms + cue->dur_ms;
    }
    if (cursor < video->dur_ms) count++;
    return count;
}
