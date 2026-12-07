#include "app.h"
#include <ctype.h>

static void print_rows(const DiffRow *rows, int nrows, const char *tag) {
    for (int i = 0; i < nrows; i += 1) {
        printf("%s row=%lld d=%lld a=%lld b=%lld\n", tag,
               rows[i].row, rows[i].d, rows[i].a, rows[i].b);
    }
}

static void print_outcome(const char *word, char *args[], const Outcome *out) {
    if (!out->ok) {
        printf("ERR %s\n", out->err);
    } else if (strcmp(word, "CREATE") == 0) {
        printf("OK CREATE %s cols=%d\n", out->name, out->cols);
    } else if (strcmp(word, "ADD") == 0) {
        printf("OK ADD %s row=%lld\n", out->name, out->row);
    } else if (strcmp(word, "SET") == 0) {
        printf("OK SET %s row=%lld col=%d val=%lld\n", out->name, out->row,
               out->col, out->val);
    } else if (strcmp(word, "DEL") == 0) {
        printf("OK DEL %s row=%lld\n", out->name, out->row);
    } else if (strcmp(word, "UNDO") == 0) {
        printf("OK UNDO n=%lld depth=%lld\n", out->n, out->depth);
    } else if (strcmp(word, "COMPARE") == 0) {
        printf("CMP %s %s common=%lld miss_a=%lld miss_b=%lld cols=%d diffs=%lld delta=%lld\n",
               args[0], args[1], out->common, out->miss_a, out->miss_b,
               out->cols, out->diffs, out->delta);
        for (int i = 0; i < out->ncols; i += 1) {
            printf("COL %d diffs=%lld delta=%lld max=%lld\n",
                   out->cols_out[i].col, out->cols_out[i].diffs,
                   out->cols_out[i].delta, out->cols_out[i].maxd);
        }
        printf("END\n");
    } else if (strcmp(word, "DIFFS") == 0) {
        printf("DIFFS %s %s col=%d n=%lld delta=%lld\n", args[0], args[1],
               out->col, out->n, out->delta);
        print_rows(out->rows_out, out->nrows, "D");
        printf("END\n");
    } else if (strcmp(word, "RANK") == 0) {
        printf("RANK col=%d k=%lld n=%lld\n", out->col, out->k, out->n);
        print_rows(out->rows_out, out->nrows, "R");
        printf("END\n");
    } else if (strcmp(word, "STATS") == 0) {
        printf("STATS %s rows=%lld cols=%lld cells=%lld sum=%lld mean=%lld min=%lld max=%lld distinct=%lld\n",
               args[0], out->stats.rows, out->stats.cols, out->stats.cells,
               out->stats.sum, out->stats.mean, out->stats.minv,
               out->stats.maxv, out->stats.distinct);
    } else if (strcmp(word, "DUMP") == 0) {
        printf("DUMP %s rows=%lld\n", out->name, out->n);
        for (int i = 0; i < out->nrows; i += 1) {
            printf("ROW %lld", out->rows_out[i].row);
            for (int j = 0; j < out->cols; j += 1) {
                printf(" %lld", out->rows_out[i].v[j]);
            }
            printf("\n");
        }
        printf("END\n");
    }
}

int main(void) {
    Store store;
    History hist;
    store_init(&store);
    hist_init(&hist);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char *word = tokens[0];
        for (int i = 0; word[i] != '\0'; i += 1) {
            word[i] = (char)toupper((unsigned char)word[i]);
        }
        if (strcmp(word, "QUIT") == 0) {
            break;
        }
        int nargs = count - 1;
        Outcome out;
        if (strcmp(word, "CREATE") == 0) {
            out = cmd_create(&store, &hist, &tokens[1], nargs);
        } else if (strcmp(word, "ADD") == 0) {
            out = cmd_add(&store, &hist, &tokens[1], nargs);
        } else if (strcmp(word, "SET") == 0) {
            out = cmd_set(&store, &hist, &tokens[1], nargs);
        } else if (strcmp(word, "DEL") == 0) {
            out = cmd_del(&store, &hist, &tokens[1], nargs);
        } else if (strcmp(word, "UNDO") == 0) {
            out = cmd_undo(&store, &hist, &tokens[1], nargs);
        } else if (strcmp(word, "COMPARE") == 0) {
            out = cmd_compare(&store, &tokens[1], nargs);
        } else if (strcmp(word, "DIFFS") == 0) {
            out = cmd_diffs(&store, &tokens[1], nargs);
        } else if (strcmp(word, "RANK") == 0) {
            out = cmd_rank(&store, &tokens[1], nargs);
        } else if (strcmp(word, "STATS") == 0) {
            out = cmd_stats(&store, &tokens[1], nargs);
        } else if (strcmp(word, "DUMP") == 0) {
            out = cmd_dump(&store, &tokens[1], nargs);
        } else {
            out = err_outcome("CMD");
        }
        print_outcome(word, &tokens[1], &out);
    }
    return 0;
}
