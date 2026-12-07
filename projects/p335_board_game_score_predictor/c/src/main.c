#include "app.h"

static void do_init(char **tokens, int count, Store *store, History *history) {
    if (count != 2) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    int capacity = 0;
    if (!parse_int(tokens[1], 1, 1000, &capacity)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (!store_reset(store, capacity)) {
        printf("ERR CAPACITY\n");
        return;
    }
    history_clear(history);
    printf("OK INIT %d\n", capacity);
}

static void do_add(char **tokens, int count, Store *store, History *history) {
    if (count != 7) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    int pid = 0;
    int skill = 0;
    int form = 0;
    int exp = 0;
    char name[PLAYER_NAME_SIZE];
    if (!parse_id(tokens[1], &pid)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (!parse_int(tokens[3], 0, 1000, &skill)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (!parse_int(tokens[4], 0, 1000, &form)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (!parse_int(tokens[5], 0, 1000, &exp)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (!parse_name(tokens[2], name, sizeof(name))) {
        printf("ERR BAD_NAME\n");
        return;
    }
    int strategy = strategy_code(tokens[6]);
    if (strategy < 0) {
        printf("ERR BAD_TYPE\n");
        return;
    }
    MutationResult added = add_player(store, pid, name, skill, form, exp, strategy);
    if (!added.ok) {
        printf("ERR %s\n", added.code);
        return;
    }
    push_add(history, pid);
    printf("OK ADD %d %s\n", pid, added.player.name);
}

static void do_record(char **tokens, int count, Store *store, History *history) {
    if (count != 4) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    int pid = 0;
    int actual = 0;
    if (!parse_id(tokens[1], &pid)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (!parse_int(tokens[3], 0, 1000, &actual)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (!is_game_type(tokens[2])) {
        printf("ERR BAD_TYPE\n");
        return;
    }
    Player before;
    memset(&before, 0, sizeof(Player));
    Player *current = find_player(store, pid);
    if (current != NULL) {
        snapshot_player(&before, current);
    }
    RecordResult result = record_result(store, pid, tokens[2], actual);
    if (!result.ok) {
        printf("ERR %s\n", result.code);
        return;
    }
    push_record(history, pid, &before);
    printf("OK RECORD %d %d %d bias=%d\n", pid, actual, result.games, result.bias);
}

static void do_predict(char **tokens, int count, Store *store) {
    if (count < 4) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!is_game_type(tokens[1])) {
        printf("ERR BAD_TYPE\n");
        return;
    }
    int picks = 0;
    if (!parse_int(tokens[2], 1, 1000, &picks)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (count - 3 != picks) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    int ids[MAX_PLAYERS];
    for (int index = 3; index < count; ++index) {
        if (!parse_id(tokens[index], &ids[index - 3])) {
            printf("ERR BAD_NUM\n");
            return;
        }
    }
    if (duplicate_selection(ids, picks)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    Player *players = (Player *)malloc(sizeof(Player) * (size_t)picks);
    Scored *scored = (Scored *)malloc(sizeof(Scored) * (size_t)picks);
    if (players == NULL || scored == NULL) {
        free(players);
        free(scored);
        printf("ERR CAPACITY\n");
        return;
    }
    for (int index = 0; index < picks; ++index) {
        Player *player = find_player(store, ids[index]);
        if (player == NULL) {
            free(players);
            free(scored);
            printf("ERR NO_PLAYER\n");
            return;
        }
        players[index] = *player;
    }
    int ranked = rank_players(players, picks, tokens[1], picks, scored);
    print_ranking(scored, ranked, tokens[1]);
    free(players);
    free(scored);
}

static void do_find(char **tokens, int count, Store *store) {
    if (count != 3) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    int low = 0;
    int high = 0;
    if (!parse_int(tokens[1], 0, 1000, &low)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (!parse_int(tokens[2], 0, 1000, &high)) {
        printf("ERR BAD_NUM\n");
        return;
    }
    if (low > high) {
        printf("ERR BAD_NUM\n");
        return;
    }
    int room = store->count > 0 ? store->count : 1;
    Player *hits = (Player *)malloc(sizeof(Player) * (size_t)room);
    if (hits == NULL) {
        printf("ERR CAPACITY\n");
        return;
    }
    int found = find_players(store, low, high, hits, store->count);
    print_matches(hits, found);
    free(hits);
}

static void do_undo(int count, Store *store, History *history) {
    if (count != 1) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    UndoResult result = perform_undo(store, history);
    if (!result.ok) {
        printf("ERR %s\n", result.kind);
        return;
    }
    printf("OK UNDO %s %d\n", result.kind, result.pid);
}

static int dispatch(char **tokens, int count, Store *store, History *history) {
    const char *cmd = tokens[0];
    if (strcmp(cmd, "QUIT") == 0) {
        return 1;
    }
    if (strcmp(cmd, "INIT") == 0) {
        do_init(tokens, count, store, history);
        return 0;
    }
    if (!store->initialized) {
        printf("ERR NO_INIT\n");
        return 0;
    }
    if (strcmp(cmd, "ADD") == 0) {
        do_add(tokens, count, store, history);
    } else if (strcmp(cmd, "RECORD") == 0) {
        do_record(tokens, count, store, history);
    } else if (strcmp(cmd, "PREDICT") == 0) {
        do_predict(tokens, count, store);
    } else if (strcmp(cmd, "FIND") == 0) {
        do_find(tokens, count, store);
    } else if (strcmp(cmd, "STATS") == 0) {
        if (count != 1) {
            printf("ERR BAD_ARGS\n");
        } else {
            print_stats(store);
        }
    } else if (strcmp(cmd, "UNDO") == 0) {
        do_undo(count, store, history);
    } else {
        printf("ERR UNKNOWN_CMD\n");
    }
    return 0;
}

int main(void) {
    static Store store;
    static History history;
    store_init(&store);
    history_init(&history);
    char line[MAX_LINE];
    char *tokens[MAX_TOKENS];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (dispatch(tokens, count, &store, &history)) {
            break;
        }
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
