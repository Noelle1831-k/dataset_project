#include "app.h"

static void print_row(FILE *out, const Record *record) {
    fprintf(out, "ROW %d %s %d %s %d\n", record->id, record->name,
            record->score, record->city, record->active);
}

static void uppercase_copy(const char *source, char *dest) {
    size_t index = 0;
    while (source[index] != '\0') {
        char ch = source[index];
        dest[index] = (ch >= 'a' && ch <= 'z') ? (char)(ch - 32) : ch;
        index += 1;
    }
    dest[index] = '\0';
}

static bool valid_op(const char *op) {
    return strcmp(op, "EQ") == 0 || strcmp(op, "NE") == 0 ||
           strcmp(op, "LT") == 0 || strcmp(op, "LE") == 0 ||
           strcmp(op, "GT") == 0 || strcmp(op, "GE") == 0;
}

static bool compare_number(long long left, long long right, const char *op) {
    if (strcmp(op, "EQ") == 0) {
        return left == right;
    }
    if (strcmp(op, "NE") == 0) {
        return left != right;
    }
    if (strcmp(op, "LT") == 0) {
        return left < right;
    }
    if (strcmp(op, "LE") == 0) {
        return left <= right;
    }
    if (strcmp(op, "GT") == 0) {
        return left > right;
    }
    return left >= right;
}

static bool compare_text(const char *left, const char *right, const char *op) {
    if (strcmp(op, "EQ") == 0) {
        return strcmp(left, right) == 0;
    }
    return strcmp(left, right) != 0;
}

void query_records(const Store *store, char args[][TOKEN_MAX], int argc, FILE *out) {
    if (argc == 1 && strcmp(args[0], "ALL") == 0) {
        RecordVec records;
        store_collect(store, &records);
        size_t index = 0;
        while (index < records.len) {
            print_row(out, &records.items[index]);
            index += 1;
        }
        fprintf(out, "COUNT %d\n", (int)records.len);
        free(records.items);
        return;
    }
    if (argc != 3) {
        fprintf(out, "ERR ARGS\n");
        return;
    }
    char op[TOKEN_MAX];
    uppercase_copy(args[1], op);
    if (!valid_op(op)) {
        fprintf(out, "ERR ARGS\n");
        return;
    }
    bool numeric = strcmp(args[0], "id") == 0 || strcmp(args[0], "score") == 0 ||
                   strcmp(args[0], "active") == 0;
    bool text = strcmp(args[0], "name") == 0 || strcmp(args[0], "city") == 0;
    if (!numeric && !text) {
        fprintf(out, "ERR ARGS\n");
        return;
    }
    long long number = 0;
    if (numeric) {
        if (!parse_integer(args[2], &number)) {
            fprintf(out, "ERR VALUE\n");
            return;
        }
    } else if (strcmp(op, "EQ") != 0 && strcmp(op, "NE") != 0) {
        fprintf(out, "ERR ARGS\n");
        return;
    } else if (!is_word(args[2])) {
        fprintf(out, "ERR VALUE\n");
        return;
    }
    RecordVec records;
    store_collect(store, &records);
    int matched = 0;
    size_t index = 0;
    while (index < records.len) {
        Record *record = &records.items[index];
        bool keep = false;
        if (strcmp(args[0], "id") == 0) {
            keep = compare_number(record->id, number, op);
        } else if (strcmp(args[0], "score") == 0) {
            keep = compare_number(record->score, number, op);
        } else if (strcmp(args[0], "active") == 0) {
            keep = compare_number(record->active, number, op);
        } else if (strcmp(args[0], "name") == 0) {
            keep = compare_text(record->name, args[2], op);
        } else {
            keep = compare_text(record->city, args[2], op);
        }
        if (keep) {
            print_row(out, record);
            matched += 1;
        }
        index += 1;
    }
    fprintf(out, "COUNT %d\n", matched);
    free(records.items);
}
