#include "app.h"

int run_engine(void) {
    Store store;
    History history;
    char line[MAX_LINE];
    char name[16];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int ntokens = tokenize_line(line, tokens, MAX_TOKENS);
        if (ntokens == 0) {
            continue;
        }
        command_name(tokens, ntokens, name);
        if (strcmp(name, "QUIT") == 0) {
            break;
        }
        if (strcmp(name, "ADD") == 0) {
            Track track;
            char error[32];
            Prediction prediction;
            if (!add_track(&store, &history, tokens + 1, ntokens - 1, &track, error)) {
                printf("%s\n", error);
            } else {
                prediction = classify(&track);
                printf("OK ADD %d %s %d\n", track.id, prediction.genre,
                       prediction.confidence);
            }
        } else if (strcmp(name, "UPDATE") == 0) {
            Track track;
            char error[32];
            Prediction prediction;
            if (!update_track(&store, &history, tokens + 1, ntokens - 1, &track, error)) {
                printf("%s\n", error);
            } else {
                prediction = classify(&track);
                printf("OK UPDATE %d %s %d\n", track.id, prediction.genre,
                       prediction.confidence);
            }
        } else if (strcmp(name, "DEL") == 0) {
            int track_id = 0;
            char error[32];
            if (!delete_track(&store, &history, tokens + 1, ntokens - 1,
                              &track_id, error)) {
                printf("%s\n", error);
            } else {
                printf("OK DEL %d\n", track_id);
            }
        } else if (strcmp(name, "UNDO") == 0) {
            char op[8];
            int track_id = 0;
            if (ntokens != 1) {
                printf("ERR ARGS\n");
            } else if (!history_undo(&history, &store, op, &track_id)) {
                printf("ERR EMPTY_HISTORY\n");
            } else {
                printf("OK UNDO %s %d\n", op, track_id);
            }
        } else if (strcmp(name, "PREDICT") == 0) {
            int track_id = 0;
            Prediction prediction;
            Track *track = NULL;
            if (ntokens != 2) {
                printf("ERR ARGS\n");
            } else if (!parse_id(tokens[1], &track_id)) {
                printf("ERR RANGE\n");
            } else {
                track = store_get(&store, track_id);
                if (track == NULL) {
                    printf("ERR NOT_FOUND\n");
                } else {
                    prediction = classify(track);
                    printf("PREDICT %d %s %d %d %d\n", track_id,
                           prediction.genre, prediction.confidence,
                           prediction.runner, prediction.margin);
                }
            }
        } else if (strcmp(name, "RANK") == 0) {
            char genre[16];
            int limit = 0;
            int index = 0;
            QueryItem rows[100];
            int found = 0;
            if (ntokens != 3) {
                printf("ERR ARGS\n");
                continue;
            }
            strncpy(genre, tokens[1], 15);
            genre[15] = '\0';
            for (index = 0; genre[index] != '\0'; index += 1) {
                genre[index] = (char)tolower((unsigned char)genre[index]);
            }
            if (strcmp(genre, "all") == 0) {
                strcpy(genre, "ALL");
            } else if (!parse_genre(genre, genre)) {
                printf("ERR GENRE\n");
                continue;
            }
            if (!parse_field(tokens[2], 1, 100, &limit)) {
                printf("ERR RANGE\n");
                continue;
            }
            found = ranked(&store, genre, limit, rows, 100);
            printf("RANK %d %s\n", found, genre);
            for (index = 0; index < found; index += 1) {
                printf("R %d %d %s %d\n", index + 1, rows[index].track.id,
                       rows[index].prediction.genre,
                       rows[index].prediction.confidence);
            }
        } else if (strcmp(name, "STATS") == 0) {
            Stats stats;
            char output[256];
            if (ntokens != 1) {
                printf("ERR ARGS\n");
            } else {
                stats = compute_stats(&store);
                format_stats(&stats, output, 256);
                printf("%s\n", output);
            }
        } else {
            printf("ERR UNKNOWN\n");
        }
    }
    history_free(&history);
    store_free(&store);
    return 0;
}

int main(void) {
    return run_engine();
}
