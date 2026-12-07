#include "app.h"

typedef struct VideoRow {
    char ident[13];
    int scenes;
    int frames;
    int duration;
} VideoRow;

typedef struct SceneRow {
    int value;
    const char *ident;
    int index;
    int start;
    int end;
} SceneRow;

static SceneRow scene_rows[MAX_VIDEOS * MAX_FRAMES];

static int compare_video_rows(const void *left, const void *right) {
    const VideoRow *a = (const VideoRow *)left;
    const VideoRow *b = (const VideoRow *)right;
    return strcmp(a->ident, b->ident);
}

static int compare_scene_rows(const void *left, const void *right) {
    const SceneRow *a = (const SceneRow *)left;
    const SceneRow *b = (const SceneRow *)right;
    if (a->value != b->value) {
        return a->value - b->value;
    }
    int by_id = strcmp(a->ident, b->ident);
    if (by_id != 0) {
        return by_id;
    }
    return a->start - b->start;
}

int scene_value(const Scene *scene, const char *metric) {
    if (equals_ci(metric, "brightness")) {
        return scene->avg_brightness;
    }
    if (equals_ci(metric, "motion")) {
        return scene->peak_motion;
    }
    if (equals_ci(metric, "frames")) {
        return scene->count;
    }
    return scene->end - scene->start + 1;
}

void handle_scene(Store *store, char **args, int argc) {
    if (argc < 1 || argc > 2) {
        emit_error("SYNTAX");
        return;
    }
    Video *video = find_video(store, args[0]);
    if (video == NULL) {
        emit_error("NOTFOUND");
        return;
    }
    long long limit = 256;
    if (argc == 2 && !parse_int(args[1], 1, 256, &limit)) {
        emit_error("ARG");
        return;
    }
    Scene scenes[MAX_FRAMES];
    int count = build_scenes(video, scenes, MAX_FRAMES);
    printf("COUNT %d\n", count);
    int shown = count;
    if ((int)limit < shown) {
        shown = (int)limit;
    }
    for (int i = 0; i < shown; ++i) {
        const Scene *scene = &scenes[i];
        printf("SCENE %s %d %d %d %d %d %d %d\n", video->ident, i + 1, scene->start,
            scene->end, scene->count, scene->avg_brightness, scene->peak_motion,
            scene->avg_hue);
    }
}

void handle_query(Store *store, char **args, int argc) {
    if (argc == 0) {
        emit_error("SYNTAX");
        return;
    }
    if (equals_ci(args[0], "VIDEOS")) {
        if (argc != 2) {
            emit_error("SYNTAX");
            return;
        }
        long long minimum = 0;
        if (!parse_int(args[1], 0, 256, &minimum)) {
            emit_error("ARG");
            return;
        }
        VideoRow found[MAX_VIDEOS];
        int found_count = 0;
        for (int i = 0; i < store->video_count; ++i) {
            Scene scenes[MAX_FRAMES];
            int count = build_scenes(&store->videos[i], scenes, MAX_FRAMES);
            if (count >= (int)minimum) {
                strcpy(found[found_count].ident, store->videos[i].ident);
                found[found_count].scenes = count;
                found[found_count].frames = store->videos[i].frame_count;
                found[found_count].duration = store->videos[i].duration;
                found_count += 1;
            }
        }
        qsort(found, (size_t)found_count, sizeof(VideoRow), compare_video_rows);
        printf("COUNT %d\n", found_count);
        for (int i = 0; i < found_count; ++i) {
            printf("V %s %d %d %d\n", found[i].ident, found[i].scenes,
                found[i].frames, found[i].duration);
        }
        return;
    }
    if (equals_ci(args[0], "SCENES")) {
        if (argc != 4) {
            emit_error("SYNTAX");
            return;
        }
        const char *metric = args[1];
        long long low = 0;
        long long high = 0;
        bool low_ok = parse_int(args[2], 0, 1000000000, &low);
        bool high_ok = parse_int(args[3], 0, 1000000000, &high);
        bool metric_ok = equals_ci(metric, "brightness") || equals_ci(metric, "motion")
            || equals_ci(metric, "frames") || equals_ci(metric, "span");
        if (!metric_ok || !low_ok) {
            emit_error("METRIC");
            return;
        }
        if (!high_ok || low > high) {
            emit_error("RANGE");
            return;
        }
        int row_count = 0;
        for (int v = 0; v < store->video_count; ++v) {
            Scene scenes[MAX_FRAMES];
            int count = build_scenes(&store->videos[v], scenes, MAX_FRAMES);
            for (int i = 0; i < count; ++i) {
                int value = scene_value(&scenes[i], metric);
                if (value < low || value > high) {
                    continue;
                }
                scene_rows[row_count].value = value;
                scene_rows[row_count].ident = store->videos[v].ident;
                scene_rows[row_count].index = i + 1;
                scene_rows[row_count].start = scenes[i].start;
                scene_rows[row_count].end = scenes[i].end;
                row_count += 1;
            }
        }
        qsort(scene_rows, (size_t)row_count, sizeof(SceneRow), compare_scene_rows);
        printf("COUNT %d\n", row_count);
        for (int i = 0; i < row_count; ++i) {
            printf("Q %s %d %d %d %d\n", scene_rows[i].ident, scene_rows[i].index,
                scene_rows[i].start, scene_rows[i].end, scene_rows[i].value);
        }
        return;
    }
    emit_error("ARG");
}
