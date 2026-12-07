#include "app.h"

void cmd_query(Store *store, char **args, int argc, char *out, size_t outsz) {
    if (argc != 4) {
        snprintf(out, outsz, "ERR ARGS");
        return;
    }
    if (!is_identifier(args[0])) {
        snprintf(out, outsz, "ERR ID");
        return;
    }
    int low = 0;
    int high = 0;
    if (!parse_int_strict(args[2], &low) || !parse_int_strict(args[3], &high)) {
        snprintf(out, outsz, "ERR TYPE");
        return;
    }
    if (!in_range(low, 1, 2147483647) || !in_range(high, low, 2147483647)) {
        snprintf(out, outsz, "ERR RANGE");
        return;
    }
    char wanted[16];
    if (strlen(args[1]) >= sizeof(wanted)) {
        snprintf(out, outsz, "ERR QUALITY");
        return;
    }
    snprintf(wanted, sizeof(wanted), "%s", args[1]);
    for (int i = 0; wanted[i] != '\0'; ++i) {
        if (wanted[i] >= 'A' && wanted[i] <= 'Z') {
            wanted[i] = (char)(wanted[i] - 'A' + 'a');
        }
    }
    if (strcmp(wanted, "any") != 0 && quality_index(wanted) < 0) {
        snprintf(out, outsz, "ERR QUALITY");
        return;
    }
    Song *song = find_song(store, args[0]);
    if (song == NULL) {
        snprintf(out, outsz, "ERR NO_SONG");
        return;
    }
    ChordRow rows[MAX_CHORDS];
    int row_count = ordered_chords(song, rows);
    size_t used = 0;
    out[0] = '\0';
    int count = 0;
    for (int i = 0; i < row_count; ++i) {
        if (rows[i].position < low || rows[i].position > high) {
            continue;
        }
        if (strcmp(wanted, "any") != 0 &&
            strcmp(rows[i].chord.quality, wanted) != 0) {
            continue;
        }
        int written = snprintf(out + used, outsz - used,
            "Q %d %d %d %s %d\n", rows[i].position, rows[i].start,
            rows[i].chord.root, rows[i].chord.quality, rows[i].chord.beats);
        if (written < 0) {
            break;
        }
        if ((size_t)written >= outsz - used) {
            used = outsz - 1;
            break;
        }
        used += (size_t)written;
        count += 1;
    }
    snprintf(out + used, outsz - used, "QEND %d", count);
}
