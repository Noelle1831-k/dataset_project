#include "app.h"

void copy_str(char *dst, size_t cap, const char *src) {
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

const char *status_name(int status) {
    if (status == STATUS_AUTO) {
        return "auto";
    }
    if (status == STATUS_MANUAL) {
        return "manual";
    }
    return "raw";
}

Video *lookup_video(AppState *state, const char *vid) {
    for (int i = 0; i < state->video_count; i += 1) {
        if (strcmp(state->videos[i].vid, vid) == 0) {
            return &state->videos[i];
        }
    }
    return NULL;
}

Video *create_video(AppState *state, const char *vid, const char *src, const char *dst, int dur) {
    if (lookup_video(state, vid) != NULL || state->video_count >= MAX_VIDEOS) {
        return NULL;
    }
    Video *video = &state->videos[state->video_count];
    memset(video, 0, sizeof(Video));
    copy_str(video->vid, sizeof(video->vid), vid);
    copy_str(video->src, sizeof(video->src), src);
    copy_str(video->dst, sizeof(video->dst), dst);
    video->dur = dur;
    video->count = 0;
    state->video_count += 1;
    return video;
}

Cue *find_cue(Video *video, int index) {
    for (int i = 0; i < video->count; i += 1) {
        if (video->cues[i].index == index) {
            return &video->cues[i];
        }
    }
    return NULL;
}

int insert_cue(Video *video, const Cue *cue) {
    if (find_cue(video, cue->index) != NULL) {
        return 0;
    }
    if (video->count >= MAX_CUES) {
        return 0;
    }
    video->cues[video->count] = *cue;
    video->count += 1;
    return 1;
}

int remove_cue(Video *video, int index) {
    for (int i = 0; i < video->count; i += 1) {
        if (video->cues[i].index == index) {
            int tail = video->count - i - 1;
            if (tail > 0) {
                memmove(&video->cues[i], &video->cues[i + 1], (size_t)tail * sizeof(Cue));
            }
            video->count -= 1;
            return 1;
        }
    }
    return 0;
}

void make_snap(const Cue *cue, Snap *snap) {
    snap->index = cue->index;
    snap->start = cue->start;
    snap->end = cue->end;
    copy_str(snap->text, sizeof(snap->text), cue->text);
    copy_str(snap->trans, sizeof(snap->trans), cue->trans);
    snap->status = cue->status;
}

void restore_snap(Video *video, const Snap *snap) {
    Cue cue;
    cue.index = snap->index;
    cue.start = snap->start;
    cue.end = snap->end;
    copy_str(cue.text, sizeof(cue.text), snap->text);
    copy_str(cue.trans, sizeof(cue.trans), snap->trans);
    cue.status = snap->status;
    Cue *existing = find_cue(video, snap->index);
    if (existing != NULL) {
        *existing = cue;
    } else {
        insert_cue(video, &cue);
    }
}

static int cmp_cue_ptr(const void *pa, const void *pb) {
    const Cue *a = *(const Cue *const *)pa;
    const Cue *b = *(const Cue *const *)pb;
    if (a->start != b->start) {
        return a->start < b->start ? -1 : 1;
    }
    if (a->index != b->index) {
        return a->index < b->index ? -1 : 1;
    }
    return 0;
}

int sort_cues(Video *video, Cue **out) {
    for (int i = 0; i < video->count; i += 1) {
        out[i] = &video->cues[i];
    }
    qsort(out, (size_t)video->count, sizeof(Cue *), cmp_cue_ptr);
    return video->count;
}
