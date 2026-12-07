#include "app.h"

static void render_room(const Room *room) {
    printf("ROOM %s %d %d %d %s\n", room->id, room->depth, room->threat,
        room->reward, status_name(room->status));
}

void query_rooms(Game *game, char args[][MAX_TOKEN], int argc) {
    if (!game->ready) {
        printf("ERR STATE\n");
        return;
    }
    if (argc == 0) {
        printf("ERR SYNTAX\n");
        return;
    }
    int count = 0;
    if (strcmp(args[0], "ALL") == 0 && argc == 1) {
        for (int index = 0; index < game->room_count; index += 1) {
            render_room(&game->rooms[index]);
        }
        count = game->room_count;
    } else if (strcmp(args[0], "STATUS") == 0 && argc == 2) {
        char wanted[MAX_TOKEN];
        snprintf(wanted, sizeof(wanted), "%s", args[1]);
        ascii_lower(wanted);
        int wanted_status = -1;
        if (strcmp(wanted, "all") == 0) {
            wanted_status = -2;
        } else if (valid_status(wanted)) {
            wanted_status = STATUS_UNEXPLORED;
            if (strcmp(wanted, "cleared") == 0) {
                wanted_status = STATUS_CLEARED;
            } else if (strcmp(wanted, "failed") == 0) {
                wanted_status = STATUS_FAILED;
            }
        } else {
            printf("ERR DOMAIN\n");
            return;
        }
        for (int index = 0; index < game->room_count; index += 1) {
            Room *room = &game->rooms[index];
            if (wanted_status == -2 || room->status == wanted_status) {
                render_room(room);
                count += 1;
            }
        }
    } else if (strcmp(args[0], "DEPTH") == 0 && argc == 3) {
        long long low;
        long long high;
        if (!parse_int(args[1], &low) || !parse_int(args[2], &high)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (low < 1 || high > 100 || low > high) {
            printf("ERR DOMAIN\n");
            return;
        }
        for (int index = 0; index < game->room_count; index += 1) {
            Room *room = &game->rooms[index];
            if (low <= room->depth && room->depth <= high) {
                render_room(room);
                count += 1;
            }
        }
    } else if (strcmp(args[0], "PREFIX") == 0 && argc == 2) {
        if (!is_identifier(args[1])) {
            printf("ERR SYNTAX\n");
            return;
        }
        size_t length = strlen(args[1]);
        for (int index = 0; index < game->room_count; index += 1) {
            Room *room = &game->rooms[index];
            if (strncmp(room->id, args[1], length) == 0) {
                render_room(room);
                count += 1;
            }
        }
    } else {
        printf("ERR SYNTAX\n");
        return;
    }
    printf("COUNT %d\n", count);
}
