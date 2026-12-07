#include "app.h"

static void uppercase_command(char *text) {
    for (size_t index = 0; text[index] != '\0'; index += 1) {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 32);
        }
    }
}

static void dispatch(Game *game, char tokens[][MAX_TOKEN], int count) {
    if (strcmp(tokens[0], "INIT") == 0) {
        long long gold;
        long long hp;
        long long capacity;
        if (count != 4 || !parse_int(tokens[1], &gold) || !parse_int(tokens[2], &hp)
            || !parse_int(tokens[3], &capacity)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (gold < 0 || gold > 1000000000LL || hp < 1 || hp > 1000000000LL
            || capacity < 1 || capacity > 1000) {
            printf("ERR DOMAIN\n");
            return;
        }
        reset_game(game, (int)gold, (int)hp, (int)capacity);
        printf("OK INIT\n");
    } else if (strcmp(tokens[0], "ADD") == 0) {
        long long depth;
        long long threat;
        long long reward;
        if (count != 5 || !is_identifier(tokens[1]) || !parse_int(tokens[2], &depth)
            || !parse_int(tokens[3], &threat) || !parse_int(tokens[4], &reward)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!in_range(depth, 1, 100) || !in_range(threat, 1, 1000) || !in_range(reward, 0, 100000)) {
            printf("ERR DOMAIN\n");
            return;
        }
        add_room(game, tokens[1], (int)depth, (int)threat, (int)reward);
    } else if (strcmp(tokens[0], "UPDATE") == 0) {
        long long threat;
        long long reward;
        if (count != 4 || !is_identifier(tokens[1]) || !parse_int(tokens[2], &threat)
            || !parse_int(tokens[3], &reward)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!in_range(threat, 1, 1000) || !in_range(reward, 0, 100000)) {
            printf("ERR DOMAIN\n");
            return;
        }
        update_room(game, tokens[1], (int)threat, (int)reward);
    } else if (strcmp(tokens[0], "REMOVE") == 0) {
        if (count != 2 || !is_identifier(tokens[1])) {
            printf("ERR SYNTAX\n");
            return;
        }
        remove_room_command(game, tokens[1]);
    } else if (strcmp(tokens[0], "DELVE") == 0) {
        long long power;
        if (count != 3 || !is_identifier(tokens[1]) || !parse_int(tokens[2], &power)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (power < 0 || power > 1000000000LL) {
            printf("ERR DOMAIN\n");
            return;
        }
        delve(game, tokens[1], power);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        undo(game);
    } else if (strcmp(tokens[0], "QUERY") == 0) {
        query_rooms(game, tokens + 1, count - 1);
    } else if (strcmp(tokens[0], "RANK") == 0) {
        long long limit;
        if (count != 2 || !parse_int(tokens[1], &limit)) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (limit < 1 || limit > 1000) {
            printf("ERR DOMAIN\n");
            return;
        }
        rank_rooms(game, (int)limit);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        build_stats(game);
    } else {
        printf("ERR SYNTAX\n");
    }
}

int main(void) {
    Game game;
    memset(&game, 0, sizeof(game));
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        uppercase_command(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&game, tokens, count);
    }
    return 0;
}
