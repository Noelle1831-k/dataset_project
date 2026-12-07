#include "app.h"

void store_init(Store *st) {
    st->video_count = 0;
    st->next_sid = 1;
    st->history_count = 0;
    st->seg_total = 0;
}

Video *get_video(Store *st, const char *vid) {
    int index = 0;
    for (index = 0; index < st->video_count; index += 1) {
        if (strcmp(st->videos[index].vid, vid) == 0) {
            return &st->videos[index];
        }
    }
    return NULL;
}

Video *add_video(Store *st, const char *vid, const char *title, int duration) {
    Video *video = NULL;
    if (st->video_count >= MAX_VIDEOS) {
        return NULL;
    }
    video = &st->videos[st->video_count];
    strcpy(video->vid, vid);
    strcpy(video->title, title);
    video->duration = duration;
    strcpy(video->font, "sans");
    video->size = 24;
    strcpy(video->color, "white");
    video->seg_count = 0;
    st->video_count += 1;
    return video;
}

int insert_segment(Store *st, const Segment *seg) {
    Video *video = get_video(st, seg->vid);
    if (video == NULL || video->seg_count >= MAX_SEGS) {
        return 0;
    }
    video->segs[video->seg_count] = *seg;
    video->seg_count += 1;
    st->seg_total += 1;
    return 1;
}

int remove_segment(Store *st, int sid, Segment *out) {
    int index = 0;
    int spot = 0;
    for (index = 0; index < st->video_count; index += 1) {
        Video *video = &st->videos[index];
        for (spot = 0; spot < video->seg_count; spot += 1) {
            if (video->segs[spot].sid == sid) {
                if (out != NULL) {
                    *out = video->segs[spot];
                }
                memmove(&video->segs[spot], &video->segs[spot + 1],
                        (size_t)(video->seg_count - spot - 1) * sizeof(Segment));
                video->seg_count -= 1;
                st->seg_total -= 1;
                return 1;
            }
        }
    }
    return 0;
}

int drop_video(Store *st, const char *vid) {
    int index = 0;
    for (index = 0; index < st->video_count; index += 1) {
        if (strcmp(st->videos[index].vid, vid) == 0) {
            st->seg_total -= st->videos[index].seg_count;
            memmove(&st->videos[index], &st->videos[index + 1],
                    (size_t)(st->video_count - index - 1) * sizeof(Video));
            st->video_count -= 1;
            return 1;
        }
    }
    return 0;
}

int sorted_segments(const Video *video, Segment *out, int max) {
    int count = video->seg_count;
    int index = 0;
    int spot = 0;
    if (count > max) {
        count = max;
    }
    for (index = 0; index < count; index += 1) {
        Segment key = video->segs[index];
        spot = index;
        while (spot > 0) {
            Segment *prev = &out[spot - 1];
            if (prev->start > key.start ||
                (prev->start == key.start && prev->sid > key.sid)) {
                out[spot] = *prev;
                spot -= 1;
            } else {
                break;
            }
        }
        out[spot] = key;
    }
    return count;
}
