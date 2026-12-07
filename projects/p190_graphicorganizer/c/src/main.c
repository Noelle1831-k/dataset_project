#include "app.h"

static Store store;
static History history;
static Item listed[MAX_ITEMS];

static int run_command(const char *command, char fields[MAX_FIELDS][TOKEN_CAP],
                       int count) {
    if (strcmp(command, "QUIT") == 0) {
        return 0;
    }
    if (strcmp(command, "ADD") == 0 || strcmp(command, "UPDATE") == 0) {
        Item item;
        const char *error = parse_element(fields + 1, count - 1, &item);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return 1;
        }
        if (strcmp(command, "ADD") == 0) {
            error = add_element(&store, &history, &item);
        } else {
            error = update_element(&store, &history, &item);
        }
        if (error != NULL) {
            printf("ERR %s\n", error);
        } else {
            printf("OK %s %s\n", command, item.id);
        }
        return 1;
    }
    if (strcmp(command, "DELETE") == 0) {
        if (count != 2) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        const char *error = delete_element(&store, &history, fields[1]);
        if (error != NULL) {
            printf("ERR %s\n", error);
        } else {
            printf("OK DELETE %s\n", fields[1]);
        }
        return 1;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        char op[8];
        char ident[ID_CAP];
        const char *error = history_undo(&store, &history, op, ident);
        if (error != NULL) {
            printf("ERR %s\n", error);
        } else {
            printf("OK UNDO %s %s\n", op, ident);
        }
        return 1;
    }
    if (strcmp(command, "LIST") == 0) {
        long long layer = -1;
        const char *error = parse_layer(fields + 1, count - 1, &layer);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return 1;
        }
        int selected = list_items(&store, layer, listed, MAX_ITEMS);
        printf("LIST %d\n", selected);
        int index = 0;
        while (index < selected) {
            Item *item = &listed[index];
            printf("%s %lld %lld %lld %lld %lld %s\n", item->id, item->x,
                   item->y, item->w, item->h, item->layer, item->label);
            index += 1;
        }
        return 1;
    }
    if (strcmp(command, "TOP") == 0) {
        long long limit = 0;
        const char *error = parse_rank(fields + 1, count - 1, &limit);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return 1;
        }
        RankRow rows[MAX_ITEMS];
        int selected = rank_summary(&store, limit, rows, MAX_ITEMS);
        printf("TOP %d\n", selected);
        int index = 0;
        while (index < selected) {
            printf("%d %s %lld\n", rows[index].rank, rows[index].id,
                   rows[index].area);
            index += 1;
        }
        return 1;
    }
    if (strcmp(command, "OVERLAP") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        Overlap result;
        compute_overlap(&store, &result);
        printf("OVERLAP %lld %lld %lld\n", result.pairs, result.total,
               result.maximum);
        if (result.has_best) {
            printf("PAIR %s %s %lld\n", result.first, result.second,
                   result.maximum);
        }
        return 1;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        Stats summary;
        compute_stats(&store, &summary);
        printf("STATS %lld %lld %lld %lld %lld %lld %lld %d\n", summary.count,
               summary.total, summary.mean, summary.minx, summary.miny,
               summary.maxx, summary.maxy, summary.layer_count);
        int index = 0;
        while (index < summary.layer_count) {
            printf("LAYER %lld %lld\n", summary.layers[index],
                   summary.layer_counts[index]);
            index += 1;
        }
        return 1;
    }
    printf("ERR COMMAND\n");
    return 1;
}

int main(void) {
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char fields[MAX_FIELDS][TOKEN_CAP];
        int count = split_fields(line, fields);
        if (count == 0) {
            continue;
        }
        char command[TOKEN_CAP];
        copy_text(command, TOKEN_CAP, fields[0]);
        size_t index = 0;
        while (index < strlen(command)) {
            command[index] = (char)toupper((unsigned char)command[index]);
            index += 1;
        }
        if (!run_command(command, fields, count)) {
            break;
        }
    }
    return 0;
}
