#include "app.h"

void cmd_list(Store *store, char tokens[][TOKEN_MAX], int argc) {
    const char *field = NULL;
    const char *value = NULL;
    if (argc == 2) {
        field = tokens[0];
        value = tokens[1];
        if (strcmp(field, "MODE") != 0 && strcmp(field, "FROM") != 0 &&
            strcmp(field, "TO") != 0) {
            printf("ERR ARGS\n");
            return;
        }
        if (strcmp(field, "MODE") == 0) {
            if (!parse_mode(value)) {
                printf("ERR SYNTAX\n");
                return;
            }
        } else if (!valid_name(value)) {
            printf("ERR SYNTAX\n");
            return;
        }
    } else if (argc != 0) {
        printf("ERR ARGS\n");
        return;
    }

    int total = 0;
    Leg *legs = store_all(store, &total);
    if (legs == NULL) {
        printf("ERR STATE\n");
        return;
    }
    int selected = 0;
    for (int i = 0; i < total; i += 1) {
        const Leg *leg = &legs[i];
        if (field != NULL && strcmp(field, "MODE") == 0 && strcmp(leg->mode, value) != 0) {
            continue;
        }
        if (field != NULL && strcmp(field, "FROM") == 0 && strcmp(leg->src, value) != 0) {
            continue;
        }
        if (field != NULL && strcmp(field, "TO") == 0 && strcmp(leg->dst, value) != 0) {
            continue;
        }
        selected += 1;
    }
    printf("OK %d\n", selected);
    for (int i = 0; i < total; i += 1) {
        const Leg *leg = &legs[i];
        if (field != NULL && strcmp(field, "MODE") == 0 && strcmp(leg->mode, value) != 0) {
            continue;
        }
        if (field != NULL && strcmp(field, "FROM") == 0 && strcmp(leg->src, value) != 0) {
            continue;
        }
        if (field != NULL && strcmp(field, "TO") == 0 && strcmp(leg->dst, value) != 0) {
            continue;
        }
        printf("%s %s %s %s %d %d %d %d\n", leg->id, leg->src, leg->dst, leg->mode,
               leg->dist, leg->cost, leg->mins, leg->traffic);
    }
    free(legs);
}
