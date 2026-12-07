#include "app.h"

static const char *LEX_EN[12] = {"the", "and", "is", "to", "of", "you", "we", "this", "that", "with", "for", "from"};
static const char *LEX_ES[12] = {"el", "y", "es", "a", "de", "tu", "nos", "este", "ese", "con", "para", "desde"};
static const char *LEX_FR[12] = {"le", "et", "est", "a", "de", "tu", "nous", "ce", "cette", "avec", "pour", "depuis"};
static const char *LEX_DE[12] = {"der", "und", "ist", "zu", "von", "du", "wir", "dies", "das", "mit", "fur", "aus"};

int hash_word(const char *word) {
    int acc = 7;
    for (size_t i = 0; word[i] != '\0'; i += 1) {
        acc = (acc * 31 + (int)word[i]) % 1000009;
    }
    return acc;
}

void translate_text(const char *text, const char *dst, char *out) {
    const char **lex = LEX_EN;
    if (strcmp(dst, "es") == 0) {
        lex = LEX_ES;
    } else if (strcmp(dst, "fr") == 0) {
        lex = LEX_FR;
    } else if (strcmp(dst, "de") == 0) {
        lex = LEX_DE;
    }
    size_t pos = 0;
    size_t out_pos = 0;
    int first = 1;
    while (1) {
        size_t stop = pos;
        while (text[stop] != '\0' && text[stop] != ' ') {
            stop += 1;
        }
        char word[MAX_TEXT + 1];
        size_t len = stop - pos;
        if (len > MAX_TEXT) {
            len = MAX_TEXT;
        }
        memcpy(word, text + pos, len);
        word[len] = '\0';
        int acc = hash_word(word);
        int slot = (acc + (int)len) % 12;
        if (!first) {
            out[out_pos] = ' ';
            out_pos += 1;
        }
        size_t pick_len = strlen(lex[slot]);
        memcpy(out + out_pos, lex[slot], pick_len);
        out_pos += pick_len;
        first = 0;
        if (text[stop] == '\0') {
            break;
        }
        pos = stop + 1;
    }
    out[out_pos] = '\0';
}

static Snap *alloc_snaps(int count) {
    if (count <= 0) {
        return NULL;
    }
    return (Snap *)malloc((size_t)count * sizeof(Snap));
}

void do_setup(AppState *state, char **args, int nargs) {
    if (nargs != 4) {
        printf("ERR ARGC\n");
        return;
    }
    if (!valid_id(args[0])) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!valid_lang(args[1]) || !valid_lang(args[2])) {
        printf("ERR LANG\n");
        return;
    }
    long long dur = 0;
    if (!parse_int(args[3], &dur)) {
        printf("ERR NUM\n");
        return;
    }
    if (dur <= 0 || dur > 3600000LL) {
        printf("ERR RANGE\n");
        return;
    }
    if (lookup_video(state, args[0]) != NULL) {
        printf("ERR DUP_VIDEO\n");
        return;
    }
    if (state->video_count >= MAX_VIDEOS) {
        printf("ERR LIMIT\n");
        return;
    }
    create_video(state, args[0], args[1], args[2], (int)dur);
    printf("OK SETUP %s %s %s %lld\n", args[0], args[1], args[2], dur);
}

void do_add(AppState *state, char **args, int nargs) {
    if (nargs < 5) {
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
    int index = 0;
    if (!parse_index(args[1], &index)) {
        printf("ERR NUM\n");
        return;
    }
    long long start = 0;
    long long end = 0;
    if (!parse_int(args[2], &start) || !parse_int(args[3], &end)) {
        printf("ERR NUM\n");
        return;
    }
    char text[MAX_TEXT + 1];
    if (!join_text(args, 4, nargs, text)) {
        printf("ERR TEXT\n");
        return;
    }
    if (start < 0 || end <= start || end > video->dur) {
        printf("ERR RANGE\n");
        return;
    }
    if (find_cue(video, index) != NULL) {
        printf("ERR DUP_INDEX\n");
        return;
    }
    if (video->count >= MAX_CUES) {
        printf("ERR LIMIT\n");
        return;
    }
    Cue cue;
    memset(&cue, 0, sizeof(Cue));
    cue.index = index;
    cue.start = (int)start;
    cue.end = (int)end;
    copy_str(cue.text, sizeof(cue.text), text);
    cue.status = STATUS_RAW;
    insert_cue(video, &cue);
    Record record;
    memset(&record, 0, sizeof(Record));
    copy_str(record.op, sizeof(record.op), "ADD");
    copy_str(record.vid, sizeof(record.vid), video->vid);
    record.after_count = 1;
    record.after = alloc_snaps(1);
    make_snap(&cue, &record.after[0]);
    push_record(state, &record);
    printf("OK ADD %s %d\n", video->vid, index);
}

void do_trans(AppState *state, char **args, int nargs) {
    if (nargs < 3) {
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
    int index = 0;
    if (!parse_index(args[1], &index)) {
        printf("ERR NUM\n");
        return;
    }
    Cue *cue = find_cue(video, index);
    if (cue == NULL) {
        printf("ERR NO_CUE\n");
        return;
    }
    char text[MAX_TEXT + 1];
    if (!join_text(args, 2, nargs, text)) {
        printf("ERR TEXT\n");
        return;
    }
    Record record;
    memset(&record, 0, sizeof(Record));
    copy_str(record.op, sizeof(record.op), "TRANS");
    copy_str(record.vid, sizeof(record.vid), video->vid);
    record.before_count = 1;
    record.before = alloc_snaps(1);
    make_snap(cue, &record.before[0]);
    copy_str(cue->trans, sizeof(cue->trans), text);
    cue->status = STATUS_MANUAL;
    record.after_count = 1;
    record.after = alloc_snaps(1);
    make_snap(cue, &record.after[0]);
    push_record(state, &record);
    printf("OK TRANS %s %d manual\n", video->vid, index);
}

void do_edit(AppState *state, char **args, int nargs) {
    if (nargs != 4) {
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
    int index = 0;
    if (!parse_index(args[1], &index)) {
        printf("ERR NUM\n");
        return;
    }
    Cue *cue = find_cue(video, index);
    if (cue == NULL) {
        printf("ERR NO_CUE\n");
        return;
    }
    long long start = 0;
    long long end = 0;
    if (!parse_int(args[2], &start) || !parse_int(args[3], &end)) {
        printf("ERR NUM\n");
        return;
    }
    if (start < 0 || end <= start || end > video->dur) {
        printf("ERR RANGE\n");
        return;
    }
    Record record;
    memset(&record, 0, sizeof(Record));
    copy_str(record.op, sizeof(record.op), "EDIT");
    copy_str(record.vid, sizeof(record.vid), video->vid);
    record.before_count = 1;
    record.before = alloc_snaps(1);
    make_snap(cue, &record.before[0]);
    cue->start = (int)start;
    cue->end = (int)end;
    record.after_count = 1;
    record.after = alloc_snaps(1);
    make_snap(cue, &record.after[0]);
    push_record(state, &record);
    printf("OK EDIT %s %d %lld %lld\n", video->vid, index, start, end);
}

void do_del(AppState *state, char **args, int nargs) {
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
    int index = 0;
    if (!parse_index(args[1], &index)) {
        printf("ERR NUM\n");
        return;
    }
    Cue *cue = find_cue(video, index);
    if (cue == NULL) {
        printf("ERR NO_CUE\n");
        return;
    }
    Record record;
    memset(&record, 0, sizeof(Record));
    copy_str(record.op, sizeof(record.op), "DEL");
    copy_str(record.vid, sizeof(record.vid), video->vid);
    record.before_count = 1;
    record.before = alloc_snaps(1);
    make_snap(cue, &record.before[0]);
    remove_cue(video, index);
    push_record(state, &record);
    printf("OK DEL %s %d\n", video->vid, index);
}

void do_auto(AppState *state, char **args, int nargs) {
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
    int count = sort_cues(video, rows);
    Record record;
    memset(&record, 0, sizeof(Record));
    copy_str(record.op, sizeof(record.op), "AUTO");
    copy_str(record.vid, sizeof(record.vid), video->vid);
    record.before = alloc_snaps(count);
    record.after = alloc_snaps(count);
    for (int i = 0; i < count; i += 1) {
        Cue *cue = rows[i];
        if (cue->status != STATUS_RAW) {
            continue;
        }
        make_snap(cue, &record.before[record.before_count]);
        record.before_count += 1;
        translate_text(cue->text, video->dst, cue->trans);
        cue->status = STATUS_AUTO;
        make_snap(cue, &record.after[record.after_count]);
        record.after_count += 1;
    }
    if (record.before_count > 0) {
        push_record(state, &record);
    } else {
        free(record.before);
        free(record.after);
    }
    printf("OK AUTO %s %d\n", video->vid, record.before_count);
}
