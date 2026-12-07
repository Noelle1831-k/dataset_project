#include "app.h"

void sorted_faces(const int *dice, int n, int *arr) {
    for (int i = 0; i < n; i += 1) {
        arr[i] = dice[i];
    }
    for (int i = 1; i < n; i += 1) {
        int cur = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > cur) {
            arr[j + 1] = arr[j];
            j -= 1;
        }
        arr[j + 1] = cur;
    }
}

int is_straight(const int *arr, int n) {
    int i = 1;
    while (i < n) {
        if (arr[i] != arr[i - 1] + 1) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

void score_roll(const int *dice, int n, int total, int sides, int *score, char *kind) {
    int arr[MAX_DICE];
    sorted_faces(dice, n, arr);
    if (n >= 2 && arr[0] == arr[n - 1]) {
        *score = total * 10 + n * sides * 5;
        snprintf(kind, MAX_KIND, "UNIFORM");
    } else if (n >= 3 && is_straight(arr, n)) {
        *score = total * 10 + 25 + n * 3;
        snprintf(kind, MAX_KIND, "STRAIGHT");
    } else if (total * 5 >= 4 * n * sides) {
        *score = total * 10 + 15;
        snprintf(kind, MAX_KIND, "HIGH");
    } else {
        *score = total * 10;
        snprintf(kind, MAX_KIND, "PLAIN");
    }
}

int better(const Roll *a, const Roll *b) {
    if (a->score != b->score) {
        return a->score > b->score;
    }
    if (a->total != b->total) {
        return a->total > b->total;
    }
    return a->id < b->id;
}

void format_faces(const int *dice, int n, char *buf, size_t cap) {
    int used = 0;
    for (int i = 0; i < n; i += 1) {
        if (i > 0 && (size_t)used < cap - 1) {
            buf[used] = ' ';
            used += 1;
        }
        if ((size_t)used >= cap - 1) {
            break;
        }
        used += snprintf(buf + used, cap - (size_t)used, "%d", dice[i]);
        if ((size_t)used >= cap - 1) {
            break;
        }
    }
    buf[used] = '\0';
}

void cmd_rank(State *st, char *toks[], int n, char *out, size_t cap) {
    if (!st->ready) {
        out_line(out, cap, "ERR E_STATE");
        return;
    }
    if (n != 2) {
        out_line(out, cap, "ERR E_ARGS");
        return;
    }
    int k = 0;
    if (!parse_int(toks[1], &k)) {
        out_line(out, cap, "ERR E_ARGS");
        return;
    }
    if (k < 1 || k > MAX_ROLLS) {
        out_line(out, cap, "ERR E_RANGE");
        return;
    }
    Roll arr[MAX_ROLLS];
    int total = st->nrolls;
    for (int i = 0; i < total; i += 1) {
        arr[i] = st->rolls[i];
    }
    for (int i = 0; i < total; i += 1) {
        int pick = i;
        for (int j = i + 1; j < total; j += 1) {
            if (better(&arr[j], &arr[pick])) {
                pick = j;
            }
        }
        if (pick != i) {
            Roll tmp = arr[i];
            arr[i] = arr[pick];
            arr[pick] = tmp;
        }
    }
    int shown = (k < total) ? k : total;
    for (int pos = 0; pos < shown; pos += 1) {
        Roll *rec = &arr[pos];
        out_line(out, cap, "RANK %d %d %d %d KIND=%s",
                 pos + 1, rec->id, rec->score, rec->total, rec->kind);
    }
    out_line(out, cap, "OK RANK k=%d", shown);
}
