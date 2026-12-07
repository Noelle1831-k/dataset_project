#include "app.h"

int main(void) {
    Store store;
    store_init(&store);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[32];
        int count = 0;
        if (!split_line(line, tokens, 32, &count)) {
            continue;
        }
        Parsed parsed = parse_command(tokens, count);
        if (parsed.is_error) {
            printf("ERR %s\n", parsed.err);
            continue;
        }
        if (parsed.is_quit) {
            break;
        }
        if (strcmp(parsed.cmd, "ADD") == 0) {
            Vehicle *vehicle = NULL;
            const char *err = add_vehicle(&store, &parsed, &vehicle);
            if (err != NULL) {
                printf("ERR %s\n", err);
            } else {
                printf("OK ADD %s %lld\n", vehicle->vid, vehicle->next_due);
            }
        } else if (strcmp(parsed.cmd, "SERVICE") == 0) {
            Vehicle *vehicle = NULL;
            const char *err = service_vehicle(&store, &parsed, &vehicle);
            if (err != NULL) {
                printf("ERR %s\n", err);
            } else {
                printf("OK SERVICE %s %lld %lld %lld\n", vehicle->vid,
                       vehicle->next_due, vehicle->total_cost,
                       vehicle->service_count);
            }
        } else if (strcmp(parsed.cmd, "DRIVE") == 0) {
            Vehicle *vehicle = NULL;
            const char *err = drive_vehicle(&store, &parsed, &vehicle);
            if (err != NULL) {
                printf("ERR %s\n", err);
            } else {
                printf("OK DRIVE %s %lld %s\n", vehicle->vid,
                       vehicle->odometer, due_status(vehicle));
            }
        } else if (strcmp(parsed.cmd, "DUE") == 0) {
            int shown = 0;
            DueRow *rows = due_list(&store, parsed.a, &shown);
            printf("DUE %d\n", shown);
            int i = 0;
            while (i < shown) {
                printf("D %s %lld %lld\n", rows[i].vid, rows[i].remaining,
                       rows[i].next_due);
                i++;
            }
            free(rows);
        } else if (strcmp(parsed.cmd, "HIST") == 0) {
            Vehicle *vehicle = store_find(&store, parsed.vid);
            if (vehicle == NULL) {
                printf("ERR NOENT\n");
            } else {
                char header[256];
                history_header(vehicle, header, sizeof(header));
                printf("%s\n", header);
                int shown = 0;
                Event *rows = history_rows(vehicle, &shown);
                int i = 0;
                while (i < shown) {
                    printf("E %lld %lld %s\n", rows[i].mileage, rows[i].cost,
                           rows[i].stype);
                    i++;
                }
                free(rows);
            }
        } else if (strcmp(parsed.cmd, "RANK") == 0) {
            int shown = 0;
            RankRow *rows = ranked_rows(&store, parsed.a, &shown);
            char header[256];
            rank_header(shown, &store, header, sizeof(header));
            printf("%s\n", header);
            int i = 0;
            while (i < shown) {
                printf("V %lld %s %lld %lld %lld\n", rows[i].rank,
                       rows[i].vid, rows[i].metric, rows[i].total_cost,
                       rows[i].count);
                i++;
            }
            free(rows);
        } else if (strcmp(parsed.cmd, "UNDO") == 0) {
            const char *kind = undo(&store);
            if (kind == NULL) {
                printf("ERR EMPTY\n");
            } else {
                printf("OK UNDO %s\n", kind);
            }
        }
    }
    store_free(&store);
    return 0;
}
