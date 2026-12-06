#include "app.h"

int query_matches(const char *text, const char *keyword) {
    if (keyword == NULL) {
        return 1;
    }
    return strstr(text, keyword) != NULL;
}

void query_show(Store *store, char *args[], int nargs, FILE *stream) {
    char keyword[MAX_WORD_LEN];
    const char *filter = NULL;
    Song *song;
    int result;
    int shown = 0;
    int index;
    if (nargs < 1 || nargs > 2) {
        fprintf(stream, "ERR ARGS\n");
        return;
    }
    if (!valid_id(args[0])) {
        fprintf(stream, "ERR ID\n");
        return;
    }
    song = store_find(store, args[0]);
    if (song == NULL) {
        fprintf(stream, "ERR NO_SONG\n");
        return;
    }
    if (nargs == 2) {
        result = normalize_token(args[1], keyword, MAX_WORD_LEN);
        if (result == 0) {
            fprintf(stream, "ERR TEXT\n");
            return;
        }
        if (result < 0) {
            fprintf(stream, "ERR LIMIT\n");
            return;
        }
        filter = keyword;
    }
    fprintf(stream, "SONG %s %s %d\n", song->id, song->genre, song->line_count);
    index = 0;
    while (index < song->line_count) {
        if (query_matches(song->lines[index], filter)) {
            fprintf(stream, "LINE %d %s\n", index + 1, song->lines[index]);
            shown += 1;
        }
        index += 1;
    }
    fprintf(stream, "END %d %d\n", shown, song->line_count);
}
