#include "app.h"

static void print_error(const char *code)
{
    printf("ERR %s\n", code);
}

static void run_list(Store *st)
{
    Series *rows[MAX_SERIES];
    int n = query_list(st, rows);
    printf("LIST %d\n", n);
    for (int i = 0; i < n; i += 1) {
        printf("S %s %s %d\n", rows[i]->id, rows[i]->label, series_count(rows[i]));
    }
}

static void run_range(Store *st, const Request *req)
{
    Point *pts = NULL;
    int n = query_range(st, req->id, (int)req->lo, (int)req->hi, &pts);
    if (n < 0) {
        print_error("ID");
        return;
    }
    printf("RANGE %s %d\n", req->id, n);
    for (int i = 0; i < n; i += 1) {
        printf("P %d %d\n", pts[i].x, pts[i].y);
    }
    free(pts);
}

static void run_stats(Store *st, const Request *req)
{
    Series *sr = store_find(st, req->id);
    if (sr == NULL) {
        print_error("ID");
        return;
    }
    Stats stats;
    if (!compute_stats(sr, &stats)) {
        print_error("EMPTY");
        return;
    }
    printf("STATS %s %d %lld %lld %lld %lld %lld %lld\n", req->id, stats.n,
           stats.sum, stats.min, stats.max, stats.mean, stats.median, stats.mad);
}

static void run_trend(Store *st, const Request *req)
{
    Series *sr = store_find(st, req->id);
    if (sr == NULL) {
        print_error("ID");
        return;
    }
    Trend trend;
    if (!compute_trend(sr, &trend)) {
        print_error("EMPTY");
        return;
    }
    printf("TREND %s %d %lld %s\n", req->id, trend.n, trend.slope, trend.dir);
}

static void run_forecast(Store *st, const Request *req)
{
    Series *sr = store_find(st, req->id);
    if (sr == NULL) {
        print_error("ID");
        return;
    }
    Point rows[100];
    int steps = (int)req->steps;
    int n = forecast(sr, steps, rows);
    if (n == 0) {
        print_error("EMPTY");
        return;
    }
    printf("FORECAST %s %d\n", req->id, n);
    for (int i = 0; i < n; i += 1) {
        printf("F %d %d\n", rows[i].x, rows[i].y);
    }
}

static void run_rank(Store *st, const Request *req)
{
    RankRow rows[MAX_SERIES];
    int n = rank_series(st, (int)req->k, rows);
    printf("RANK %d\n", n);
    for (int i = 0; i < n; i += 1) {
        printf("R %d %s %lld\n", i + 1, rows[i].id, rows[i].slope);
    }
}

static void dispatch(Store *st, History *hist, const Request *req)
{
    if (strcmp(req->cmd, "CREATE") == 0) {
        const char *code = apply_create(st, hist, req->id, req->label);
        if (strcmp(code, "OK") != 0) {
            print_error(code);
        } else {
            printf("CREATED %s\n", req->id);
        }
    } else if (strcmp(req->cmd, "ADD") == 0) {
        const char *code = apply_add(st, hist, req->id, (int)req->x, (int)req->y);
        if (strcmp(code, "OK") != 0) {
            print_error(code);
        } else {
            printf("PUT %s %lld %lld\n", req->id, req->x, req->y);
        }
    } else if (strcmp(req->cmd, "DEL") == 0) {
        const char *code = apply_del(st, hist, req->id, (int)req->x);
        if (strcmp(code, "OK") != 0) {
            print_error(code);
        } else {
            printf("DELETED %s %lld\n", req->id, req->x);
        }
    } else if (strcmp(req->cmd, "LIST") == 0) {
        run_list(st);
    } else if (strcmp(req->cmd, "RANGE") == 0) {
        run_range(st, req);
    } else if (strcmp(req->cmd, "STATS") == 0) {
        run_stats(st, req);
    } else if (strcmp(req->cmd, "TREND") == 0) {
        run_trend(st, req);
    } else if (strcmp(req->cmd, "FORECAST") == 0) {
        run_forecast(st, req);
    } else if (strcmp(req->cmd, "RANK") == 0) {
        run_rank(st, req);
    } else if (strcmp(req->cmd, "UNDO") == 0) {
        char op[OP_CAP];
        if (!history_undo(hist, st, op, sizeof(op))) {
            print_error("EMPTY");
        } else {
            printf("UNDONE %s\n", op);
        }
    }
}

static char *read_line(FILE *input)
{
    size_t cap = 128;
    size_t len = 0;
    char *buf = (char *)malloc(cap);
    if (buf == NULL) {
        return NULL;
    }
    int ch = fgetc(input);
    while (ch != EOF && ch != '\n') {
        if (len + 2 > cap) {
            size_t next = cap * 2;
            char *grown = (char *)realloc(buf, next);
            if (grown == NULL) {
                free(buf);
                return NULL;
            }
            buf = grown;
            cap = next;
        }
        buf[len] = (char)ch;
        len += 1;
        ch = fgetc(input);
    }
    if (ch == EOF && len == 0) {
        free(buf);
        return NULL;
    }
    buf[len] = '\0';
    return buf;
}

static char *trim_text(char *text)
{
    while (*text != '\0' && isspace((unsigned char)*text)) {
        text += 1;
    }
    size_t len = strlen(text);
    while (len > 0 && isspace((unsigned char)text[len - 1])) {
        len -= 1;
    }
    text[len] = '\0';
    return text;
}

int main(void)
{
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char *line = NULL;
    while ((line = read_line(stdin)) != NULL) {
        char *text = trim_text(line);
        if (text[0] == '\0') {
            free(line);
            continue;
        }
        if (strcmp(text, "QUIT") == 0) {
            free(line);
            break;
        }
        Request req;
        int kind = parse_line(text, &req);
        if (kind == REQ_ERROR) {
            print_error(req.err);
        } else if (kind == REQ_CALL) {
            dispatch(&store, &history, &req);
        }
        free(line);
    }
    history_clear(&history);
    store_free(&store);
    return 0;
}
