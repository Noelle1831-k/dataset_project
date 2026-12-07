#include "app.h"

void handle_video(Store *store, char **args, int argc) {
    if (argc == 0) {
        emit_error("SYNTAX");
        return;
    }
    if (equals_ci(args[0], "NEW")) {
        if (argc != 4) {
            emit_error("SYNTAX");
            return;
        }
        const char *ident = args[1];
        const char *title = args[2];
        long long duration = 0;
        if (!is_ident(ident) || !is_title(title) || !parse_int(args[3], 1000, 3600000, &duration)) {
            emit_error("ARG");
            return;
        }
        if (find_video(store, ident) != NULL) {
            emit_error("DUP");
            return;
        }
        if (store->video_count >= MAX_VIDEOS) {
            emit_error("CAPACITY");
            return;
        }
        remember(store);
        Video *video = &store->videos[store->video_count];
        strcpy(video->ident, ident);
        strcpy(video->title, title);
        video->duration = (int)duration;
        video->frame_count = 0;
        store->video_count += 1;
        printf("OK VIDEO %s\n", ident);
        return;
    }
    if (equals_ci(args[0], "SET")) {
        if (argc != 4) {
            emit_error("SYNTAX");
            return;
        }
        const char *ident = args[1];
        const char *title = args[2];
        long long duration = 0;
        if (!is_ident(ident) || !is_title(title) || !parse_int(args[3], 1000, 3600000, &duration)) {
            emit_error("ARG");
            return;
        }
        Video *video = find_video(store, ident);
        if (video == NULL) {
            emit_error("NOTFOUND");
            return;
        }
        if (video->frame_count > 0) {
            int largest = 0;
            for (int i = 0; i < video->frame_count; ++i) {
                if (video->frames[i].ts > largest) {
                    largest = video->frames[i].ts;
                }
            }
            if (duration <= largest) {
                emit_error("ARG");
                return;
            }
        }
        remember(store);
        video = find_video(store, ident);
        strcpy(video->title, title);
        video->duration = (int)duration;
        printf("OK UPDATE %s\n", ident);
        return;
    }
    if (equals_ci(args[0], "DEL")) {
        if (argc != 2) {
            emit_error("SYNTAX");
            return;
        }
        int index = -1;
        for (int i = 0; i < store->video_count; ++i) {
            if (strcmp(store->videos[i].ident, args[1]) == 0) {
                index = i;
                break;
            }
        }
        if (index < 0) {
            emit_error("NOTFOUND");
            return;
        }
        remember(store);
        char ident[13];
        strcpy(ident, store->videos[index].ident);
        int frames = store->videos[index].frame_count;
        for (int i = index; i < store->video_count - 1; ++i) {
            store->videos[i] = store->videos[i + 1];
        }
        store->video_count -= 1;
        printf("OK DEL %s %d\n", ident, frames);
        return;
    }
    if (equals_ci(args[0], "GET")) {
        if (argc != 2) {
            emit_error("SYNTAX");
            return;
        }
        Video *video = find_video(store, args[1]);
        if (video == NULL) {
            emit_error("NOTFOUND");
            return;
        }
        Scene scenes[MAX_FRAMES];
        int scene_count = build_scenes(video, scenes, MAX_FRAMES);
        printf("DETAIL %s %s %d %d %d\n", video->ident, video->title, video->duration,
            video->frame_count, scene_count);
        return;
    }
    emit_error("ARG");
}

void handle_frame(Store *store, char **args, int argc) {
    if (argc == 0) {
        emit_error("SYNTAX");
        return;
    }
    if (equals_ci(args[0], "PUT")) {
        if (argc != 6) {
            emit_error("SYNTAX");
            return;
        }
        const char *ident = args[1];
        long long ts = 0;
        long long bright = 0;
        long long motion = 0;
        long long hue = 0;
        if (!is_ident(ident) || !parse_int(args[2], 0, 3600000, &ts)
            || !parse_int(args[3], 0, 100, &bright)) {
            emit_error("ARG");
            return;
        }
        if (!parse_int(args[4], 0, 100, &motion) || !parse_int(args[5], 0, 359, &hue)) {
            emit_error("ARG");
            return;
        }
        Video *video = find_video(store, ident);
        if (video == NULL) {
            emit_error("NOTFOUND");
            return;
        }
        if (ts >= video->duration) {
            emit_error("ARG");
            return;
        }
        Frame *existing = find_frame(video, (int)ts);
        if (existing == NULL && video->frame_count >= MAX_FRAMES) {
            emit_error("CAPACITY");
            return;
        }
        remember(store);
        if (existing != NULL) {
            existing->brightness = (int)bright;
            existing->motion = (int)motion;
            existing->hue = (int)hue;
        } else {
            Frame *frame = &video->frames[video->frame_count];
            frame->ts = (int)ts;
            frame->brightness = (int)bright;
            frame->motion = (int)motion;
            frame->hue = (int)hue;
            video->frame_count += 1;
            for (int i = 1; i < video->frame_count; ++i) {
                Frame hold = video->frames[i];
                int pos = i - 1;
                while (pos >= 0 && video->frames[pos].ts > hold.ts) {
                    video->frames[pos + 1] = video->frames[pos];
                    pos -= 1;
                }
                video->frames[pos + 1] = hold;
            }
        }
        Scene scenes[MAX_FRAMES];
        int count = build_scenes(video, scenes, MAX_FRAMES);
        printf("OK FRAME %s %lld %d\n", ident, ts, count);
        return;
    }
    if (equals_ci(args[0], "DEL")) {
        if (argc != 3) {
            emit_error("SYNTAX");
            return;
        }
        const char *ident = args[1];
        long long ts = 0;
        if (!is_ident(ident) || !parse_int(args[2], 0, 3600000, &ts)) {
            emit_error("ARG");
            return;
        }
        Video *video = find_video(store, ident);
        if (video == NULL) {
            emit_error("NOTFOUND");
            return;
        }
        int index = -1;
        for (int i = 0; i < video->frame_count; ++i) {
            if (video->frames[i].ts == ts) {
                index = i;
                break;
            }
        }
        if (index < 0) {
            emit_error("NOTFOUND");
            return;
        }
        remember(store);
        video = find_video(store, ident);
        for (int i = index; i < video->frame_count - 1; ++i) {
            video->frames[i] = video->frames[i + 1];
        }
        video->frame_count -= 1;
        Scene scenes[MAX_FRAMES];
        int count = build_scenes(video, scenes, MAX_FRAMES);
        printf("OK FRAME DEL %s %lld %d\n", ident, ts, count);
        return;
    }
    emit_error("ARG");
}
