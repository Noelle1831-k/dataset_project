#include "app.h"

void fmt_time(int ms, int comma, char *out) {
    int hours = ms / 3600000;
    int minutes = (ms % 3600000) / 60000;
    int seconds = (ms % 60000) / 1000;
    int millis = ms % 1000;
    snprintf(out, 32, "%02d:%02d:%02d%s%03d", hours, minutes, seconds, comma ? "," : ".", millis);
}

void do_stats(AppState *state, char **args, int nargs) {
    if (nargs != 1) {
        printf("ERR ARGC\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR BAD_ID\n");
        return;
    }
    Video *video = lookup_video(state, args[0]);
    if (video == NULL) {
        printf("ERR NO_VIDEO\n");
        return;
    }
    Cue *rows[MAX_CUES];
    int n = sort_cues(video, rows);
    int translated = 0;
    int chars = 0;
    int dur_sum = 0;
    int risk_sum = 0;
    int durs[MAX_CUES];
    for (int i = 0; i < n; i += 1) {
        Cue *cue = rows[i];
        if (cue->status != STATUS_RAW) {
            translated += 1;
        }
        chars += cue_chars(cue);
        int dur = cue->end - cue->start;
        dur_sum += dur;
        durs[i] = dur;
        risk_sum += cue_risk(cue);
    }
    int coverage = 0;
    int mean = 0;
    int median = 0;
    if (n > 0) {
        coverage = translated * 10000 / n;
        mean = dur_sum / n;
        for (int i = 1; i < n; i += 1) {
            int key = durs[i];
            int j = i - 1;
            while (j >= 0 && durs[j] > key) {
                durs[j + 1] = durs[j];
                j -= 1;
            }
            durs[j + 1] = key;
        }
        median = durs[(n - 1) / 2];
    }
    int min_start = 0;
    int max_end = 0;
    if (n > 0) {
        min_start = rows[0]->start;
        max_end = rows[n - 1]->end;
    }
    printf("STATS %s cues=%d translated=%d coverage_bp=%d chars=%d mean_ms=%d median_ms=%d min_start=%d max_end=%d risk=%d\n",
           video->vid, n, translated, coverage, chars, mean, median, min_start, max_end, risk_sum);
}

void do_export(AppState *state, char **args, int nargs) {
    if (nargs != 2) {
        printf("ERR ARGC\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR BAD_ID\n");
        return;
    }
    Video *video = lookup_video(state, args[0]);
    if (video == NULL) {
        printf("ERR NO_VIDEO\n");
        return;
    }
    const char *fmt = args[1];
    if (strcmp(fmt, "srt") != 0 && strcmp(fmt, "vtt") != 0 && strcmp(fmt, "txt") != 0) {
        printf("ERR FORMAT\n");
        return;
    }
    Cue *rows[MAX_CUES];
    int n = sort_cues(video, rows);
    printf("EXPORT %s %s %d\n", video->vid, fmt, n);
    if (strcmp(fmt, "vtt") == 0) {
        printf("WEBVTT\n\n");
    }
    for (int i = 0; i < n; i += 1) {
        Cue *cue = rows[i];
        const char *text = cue->status == STATUS_RAW ? cue->text : cue->trans;
        char t1[32];
        char t2[32];
        fmt_time(cue->start, strcmp(fmt, "srt") == 0, t1);
        fmt_time(cue->end, strcmp(fmt, "srt") == 0, t2);
        if (strcmp(fmt, "srt") == 0) {
            printf("%d\n%s --> %s\n%s\n\n", i + 1, t1, t2, text);
        } else if (strcmp(fmt, "vtt") == 0) {
            printf("%s --> %s\n%s\n\n", t1, t2, text);
        } else {
            printf("%d [%s --> %s] %s\n", i + 1, t1, t2, text);
        }
    }
}
