#include "app.h"

void store_init(Store *st) {
    st->videos = NULL;
    st->count = 0;
    st->cap = 0;
    st->history = NULL;
    st->hist_count = 0;
    st->hist_cap = 0;
    st->next_sid = 1;
}

static void video_reserve(Video *video, int need) {
    if (need <= video->seg_cap) {
        return;
    }
    int cap = video->seg_cap > 0 ? video->seg_cap : 4;
    while (cap < need) {
        cap = cap * 2;
    }
    Segment *grown = (Segment *)realloc(video->segs, (size_t)cap * sizeof(Segment));
    if (grown == NULL) {
        return;
    }
    video->segs = grown;
    video->seg_cap = cap;
}

void make_video(Video *video, const char *vid, const char *camera, const char *kind, long long duration) {
    strncpy(video->vid, vid, NAME_LEN - 1);
    video->vid[NAME_LEN - 1] = '\0';
    strncpy(video->camera, camera, NAME_LEN - 1);
    video->camera[NAME_LEN - 1] = '\0';
    strncpy(video->kind, kind, KIND_LEN - 1);
    video->kind[KIND_LEN - 1] = '\0';
    video->duration = duration;
    video->segs = NULL;
    video->seg_count = 0;
    video->seg_cap = 0;
    video->moves = 0;
    video->path = 0;
    video->posx = 0;
    video->posy = 0;
}

void video_push_seg(Video *video, const Segment *seg) {
    video_reserve(video, video->seg_count + 1);
    if (video->seg_count >= video->seg_cap) {
        return;
    }
    video->segs[video->seg_count] = *seg;
    video->seg_count = video->seg_count + 1;
}

void clone_video(const Video *src, Video *dst) {
    dst->duration = src->duration;
    strncpy(dst->vid, src->vid, NAME_LEN - 1);
    dst->vid[NAME_LEN - 1] = '\0';
    strncpy(dst->camera, src->camera, NAME_LEN - 1);
    dst->camera[NAME_LEN - 1] = '\0';
    strncpy(dst->kind, src->kind, KIND_LEN - 1);
    dst->kind[KIND_LEN - 1] = '\0';
    dst->moves = src->moves;
    dst->path = src->path;
    dst->posx = src->posx;
    dst->posy = src->posy;
    dst->segs = NULL;
    dst->seg_count = 0;
    dst->seg_cap = 0;
    if (src->seg_count > 0) {
        video_reserve(dst, src->seg_count);
        if (dst->segs != NULL) {
            int i = 0;
            while (i < src->seg_count) {
                dst->segs[i] = src->segs[i];
                i += 1;
            }
            dst->seg_count = src->seg_count;
        }
    }
}

void video_free(Video *video) {
    if (video->segs != NULL) {
        free(video->segs);
    }
    video->segs = NULL;
    video->seg_count = 0;
    video->seg_cap = 0;
}

Video *store_find(Store *st, const char *vid) {
    int i = 0;
    while (i < st->count) {
        if (strcmp(st->videos[i]->vid, vid) == 0) {
            return st->videos[i];
        }
        i += 1;
    }
    return NULL;
}

int store_exists(Store *st, const char *vid) {
    return store_find(st, vid) != NULL;
}

void store_insert(Store *st, const Video *video) {
    int i = 0;
    while (i < st->count) {
        if (strcmp(st->videos[i]->vid, video->vid) == 0) {
            video_free(st->videos[i]);
            clone_video(video, st->videos[i]);
            return;
        }
        i += 1;
    }
    if (st->count >= st->cap) {
        int cap = st->cap > 0 ? st->cap * 2 : 8;
        Video **grown = (Video **)realloc(st->videos, (size_t)cap * sizeof(Video *));
        if (grown == NULL) {
            return;
        }
        st->videos = grown;
        st->cap = cap;
    }
    Video *slot = (Video *)malloc(sizeof(Video));
    if (slot == NULL) {
        return;
    }
    clone_video(video, slot);
    st->videos[st->count] = slot;
    st->count = st->count + 1;
}

int store_remove(Store *st, const char *vid) {
    int i = 0;
    while (i < st->count) {
        if (strcmp(st->videos[i]->vid, vid) == 0) {
            video_free(st->videos[i]);
            free(st->videos[i]);
            int j = i;
            while (j + 1 < st->count) {
                st->videos[j] = st->videos[j + 1];
                j += 1;
            }
            st->count = st->count - 1;
            return 1;
        }
        i += 1;
    }
    return 0;
}

long long total_objects(const Video *video) {
    long long total = 0;
    int i = 0;
    while (i < video->seg_count) {
        total += video->segs[i].count;
        i += 1;
    }
    return total;
}

int segment_count(const Video *video) {
    return video->seg_count;
}
