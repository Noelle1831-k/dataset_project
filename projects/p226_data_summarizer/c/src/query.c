#include "app.h"

int count_matches(const Dataset *dataset, const char *group, bool filtered) {
    int count = 0;
    int index = 0;
    while (index < dataset->size) {
        if (!filtered || strcmp(dataset->rows[index].group, group) == 0) {
            count += 1;
        }
        index += 1;
    }
    return count;
}

int collect_rows(const Dataset *dataset, const char *group, Record *out,
                 int cap, bool filtered) {
    int count = 0;
    int index = 0;
    while (index < dataset->size) {
        if (!filtered || strcmp(dataset->rows[index].group, group) == 0) {
            if (count < cap) {
                out[count] = dataset->rows[index];
                count += 1;
            }
        }
        index += 1;
    }
    return count;
}

void print_row(const Record *record) {
    printf("ROW %d %s %s %d\n", record->rid, record->name, record->group,
           record->value);
}

void do_list(Store *store, Tokens *tokens) {
    if (tokens->count != 2 && tokens->count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *name = tokens->words[1];
    if (!is_ident(name)) {
        printf("ERR BAD_ARG\n");
        return;
    }
    Dataset *dataset = store_find(store, name);
    if (dataset == NULL) {
        printf("ERR NO_DS\n");
        return;
    }
    const char *group = "";
    bool filtered = false;
    if (tokens->count == 3) {
        group = tokens->words[2];
        if (!is_ident(group)) {
            printf("ERR BAD_ARG\n");
            return;
        }
        filtered = true;
    }
    int count = count_matches(dataset, group, filtered);
    printf("OK LIST %d\n", count);
    int index = 0;
    while (index < dataset->size) {
        if (!filtered || strcmp(dataset->rows[index].group, group) == 0) {
            print_row(&dataset->rows[index]);
        }
        index += 1;
    }
    printf("END\n");
}
