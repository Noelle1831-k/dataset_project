#include "app.h"

#define QUERY_MAX_RADIUS 64

typedef struct {
    int dist;
    char id[9];
} RangeRow;

static int compare_text(const void *pa, const void *pb) {
    const char *a = (const char *)pa;
    const char *b = (const char *)pb;
    return strcmp(a, b);
}

static int compare_rows(const void *pa, const void *pb) {
    const RangeRow *a = (const RangeRow *)pa;
    const RangeRow *b = (const RangeRow *)pb;
    if (a->dist != b->dist) {
        return a->dist < b->dist ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int do_query(Arena *arena, const Tokens *args, Result *res) {
    const char *kind = NULL;
    const char *err = NULL;
    if (args->count == 0) {
        return result_error(res, "SYNTAX");
    }
    kind = args->items[0];
    if (strcmp(kind, "FIGHTER") == 0) {
        char fid[9];
        Fighter *fighter = NULL;
        int len = 0;
        int alive = 0;
        err = require_arity(args, 2);
        if (err != NULL) {
            return result_error(res, err);
        }
        err = parse_id(args->items[1], fid);
        if (err != NULL) {
            return result_error(res, err);
        }
        fighter = arena_find(arena, fid);
        if (fighter == NULL) {
            return result_error(res, "ID");
        }
        alive = fighter->alive ? 1 : 0;
        res->count = 1;
        res->lines[0][0] = '\0';
        append_text(res->lines[0], MAX_LINE, &len, "OK FIGHTER ");
        append_text(res->lines[0], MAX_LINE, &len, fid);
        append_text(res->lines[0], MAX_LINE, &len, " ");
        append_int(res->lines[0], MAX_LINE, &len, fighter->x);
        append_text(res->lines[0], MAX_LINE, &len, " ");
        append_int(res->lines[0], MAX_LINE, &len, fighter->y);
        append_text(res->lines[0], MAX_LINE, &len, " ");
        append_int(res->lines[0], MAX_LINE, &len, fighter->hp);
        append_text(res->lines[0], MAX_LINE, &len, " ");
        append_int(res->lines[0], MAX_LINE, &len, fighter->armor);
        append_text(res->lines[0], MAX_LINE, &len, " ");
        append_text(res->lines[0], MAX_LINE, &len, fighter->weapon);
        append_text(res->lines[0], MAX_LINE, &len, " ");
        append_int(res->lines[0], MAX_LINE, &len, alive);
        append_text(res->lines[0], MAX_LINE, &len, " ");
        append_int(res->lines[0], MAX_LINE, &len, fighter->kills);
        return 1;
    }
    if (strcmp(kind, "CELL") == 0) {
        char ids[MAX_FIGHTERS][9];
        int found = 0;
        int x = 0;
        int y = 0;
        int len = 0;
        int i = 0;
        err = require_arity(args, 3);
        if (err != NULL) {
            return result_error(res, err);
        }
        err = parse_int_strict(args->items[1], &x);
        if (err == NULL) {
            err = parse_int_strict(args->items[2], &y);
        }
        if (err != NULL) {
            return result_error(res, err);
        }
        if (x < 0 || y < 0 || x >= arena->width || y >= arena->height) {
            return result_error(res, "RANGE");
        }
        while (i < arena->count) {
            if (arena->fighters[i].alive && arena->fighters[i].x == x && arena->fighters[i].y == y) {
                snprintf(ids[found], sizeof(ids[found]), "%s", arena->fighters[i].id);
                found += 1;
            }
            i += 1;
        }
        qsort(ids, (size_t)found, sizeof(ids[0]), compare_text);
        res->count = 1;
        res->lines[0][0] = '\0';
        append_text(res->lines[0], MAX_LINE, &len, "OK CELL ");
        append_int(res->lines[0], MAX_LINE, &len, x);
        append_text(res->lines[0], MAX_LINE, &len, " ");
        append_int(res->lines[0], MAX_LINE, &len, y);
        append_text(res->lines[0], MAX_LINE, &len, " ");
        append_int(res->lines[0], MAX_LINE, &len, found);
        i = 0;
        while (i < found) {
            append_text(res->lines[0], MAX_LINE, &len, " ");
            append_text(res->lines[0], MAX_LINE, &len, ids[i]);
            i += 1;
        }
        return 1;
    }
    if (strcmp(kind, "ALIVE") == 0) {
        err = require_arity(args, 1);
        if (err != NULL) {
            return result_error(res, err);
        }
        res->count = 1;
        snprintf(res->lines[0], MAX_LINE, "OK ALIVE %d", arena_alive_count(arena));
        return 1;
    }
    if (strcmp(kind, "RANGE") == 0) {
        RangeRow rows[MAX_FIGHTERS];
        int found = 0;
        int x = 0;
        int y = 0;
        int radius = 0;
        int len = 0;
        int i = 0;
        err = require_arity(args, 4);
        if (err != NULL) {
            return result_error(res, err);
        }
        err = parse_int_strict(args->items[1], &x);
        if (err == NULL) {
            err = parse_int_strict(args->items[2], &y);
        }
        if (err == NULL) {
            err = parse_uint(args->items[3], &radius);
        }
        if (err != NULL) {
            return result_error(res, err);
        }
        if (x < 0 || y < 0 || x >= arena->width || y >= arena->height) {
            return result_error(res, "RANGE");
        }
        if (radius > QUERY_MAX_RADIUS) {
            return result_error(res, "ARG");
        }
        while (i < arena->count) {
            if (arena->fighters[i].alive) {
                int dist = manhattan(arena->fighters[i].x, arena->fighters[i].y, x, y);
                if (dist <= radius) {
                    rows[found].dist = dist;
                    snprintf(rows[found].id, sizeof(rows[found].id), "%s", arena->fighters[i].id);
                    found += 1;
                }
            }
            i += 1;
        }
        qsort(rows, (size_t)found, sizeof(rows[0]), compare_rows);
        res->count = 1;
        res->lines[0][0] = '\0';
        append_text(res->lines[0], MAX_LINE, &len, "OK RANGE ");
        append_int(res->lines[0], MAX_LINE, &len, found);
        i = 0;
        while (i < found) {
            append_text(res->lines[0], MAX_LINE, &len, " ");
            append_text(res->lines[0], MAX_LINE, &len, rows[i].id);
            append_text(res->lines[0], MAX_LINE, &len, " ");
            append_int(res->lines[0], MAX_LINE, &len, rows[i].dist);
            i += 1;
        }
        return 1;
    }
    if (strcmp(kind, "WEAPON") == 0) {
        char ids[MAX_FIGHTERS][9];
        int found = 0;
        int len = 0;
        int i = 0;
        err = require_arity(args, 2);
        if (err != NULL) {
            return result_error(res, err);
        }
        if (!is_weapon_name(args->items[1])) {
            return result_error(res, "ARG");
        }
        while (i < arena->count) {
            if (arena->fighters[i].alive && strcmp(arena->fighters[i].weapon, args->items[1]) == 0) {
                snprintf(ids[found], sizeof(ids[found]), "%s", arena->fighters[i].id);
                found += 1;
            }
            i += 1;
        }
        qsort(ids, (size_t)found, sizeof(ids[0]), compare_text);
        res->count = 1;
        res->lines[0][0] = '\0';
        append_text(res->lines[0], MAX_LINE, &len, "OK WEAPON ");
        append_text(res->lines[0], MAX_LINE, &len, args->items[1]);
        append_text(res->lines[0], MAX_LINE, &len, " ");
        append_int(res->lines[0], MAX_LINE, &len, found);
        i = 0;
        while (i < found) {
            append_text(res->lines[0], MAX_LINE, &len, " ");
            append_text(res->lines[0], MAX_LINE, &len, ids[i]);
            i += 1;
        }
        return 1;
    }
    if (strcmp(kind, "TOP") == 0) {
        const Fighter *rows[MAX_FIGHTERS];
        int limit = 0;
        int found = 0;
        int len = 0;
        int i = 0;
        err = require_arity(args, 2);
        if (err != NULL) {
            return result_error(res, err);
        }
        err = parse_bounded(args->items[1], 1, 128, &limit);
        if (err != NULL) {
            return result_error(res, err);
        }
        while (i < arena->count) {
            rows[found] = &arena->fighters[i];
            found += 1;
            i += 1;
        }
        qsort(rows, (size_t)found, sizeof(rows[0]), rank_compare_ptr);
        if (limit < found) {
            found = limit;
        }
        res->count = 1;
        res->lines[0][0] = '\0';
        append_text(res->lines[0], MAX_LINE, &len, "OK TOP ");
        append_int(res->lines[0], MAX_LINE, &len, found);
        i = 0;
        while (i < found) {
            append_text(res->lines[0], MAX_LINE, &len, " ");
            append_text(res->lines[0], MAX_LINE, &len, rows[i]->id);
            append_text(res->lines[0], MAX_LINE, &len, " ");
            append_int(res->lines[0], MAX_LINE, &len, rows[i]->kills);
            append_text(res->lines[0], MAX_LINE, &len, " ");
            append_int(res->lines[0], MAX_LINE, &len, rows[i]->hp);
            i += 1;
        }
        return 1;
    }
    return result_error(res, "CMD");
}
