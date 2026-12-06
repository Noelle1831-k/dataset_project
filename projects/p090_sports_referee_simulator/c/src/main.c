#include "app.h"

void init_command(const char tokens[][MAX_TOKEN], int count, Match *match, Result *result) {
    if (count != 4) {
        result_add(result, "ERR ARGS");
        return;
    }
    char sport_word[MAX_TOKEN];
    upper_word(tokens[1], sport_word);
    int sport = sport_index(sport_word);
    if (sport < 0) {
        result_add(result, "ERR SPORT");
        return;
    }
    const char *home = tokens[2];
    const char *away = tokens[3];
    if (!valid_name(home) || !valid_name(away) || strcmp(home, away) == 0) {
        result_add(result, "ERR TEAM");
        return;
    }
    if (match->init) {
        result_add(result, "ERR REINIT");
        return;
    }
    match->init = 1;
    match->sport = sport;
    strncpy(match->teams[0], home, MAX_NAME);
    match->teams[0][MAX_NAME] = '\0';
    strncpy(match->teams[1], away, MAX_NAME);
    match->teams[1][MAX_NAME] = '\0';
    char line[MAX_LINE];
    snprintf(line, MAX_LINE, "OK INIT %s %s %s", sport_word, home, away);
    result_add(result, line);
}

void dispatch(const char tokens[][MAX_TOKEN], int count, Match *match,
              Record *stack, int *depth, Result *result) {
    char cmd[MAX_TOKEN];
    upper_word(tokens[0], cmd);
    if (strcmp(cmd, "INIT") == 0) {
        init_command(tokens, count, match, result);
        return;
    }
    if (strcmp(cmd, "SCORE") == 0 || strcmp(cmd, "FOUL") == 0) {
        if (!match->init) {
            result_add(result, "ERR NOINIT");
            return;
        }
        if (count != 4) {
            result_add(result, "ERR ARGS");
            return;
        }
        if (strcmp(cmd, "SCORE") == 0) {
            do_score(match, tokens[1], tokens[2], tokens[3], result);
        } else {
            do_foul(match, tokens[1], tokens[2], tokens[3], result);
        }
        if (result->applied) {
            history_push(stack, *depth, &result->record);
            *depth = *depth + 1;
        }
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (!match->init) {
            result_add(result, "ERR NOINIT");
            return;
        }
        if (count != 1) {
            result_add(result, "ERR ARGS");
            return;
        }
        history_undo(match, stack, depth, result);
        return;
    }
    if (strcmp(cmd, "STATE") == 0) {
        if (!match->init) {
            result_add(result, "ERR NOINIT");
            return;
        }
        if (count != 1) {
            result_add(result, "ERR ARGS");
            return;
        }
        state_lines(match, history_depth(*depth), result);
        return;
    }
    if (strcmp(cmd, "TEAM") == 0) {
        if (!match->init) {
            result_add(result, "ERR NOINIT");
            return;
        }
        if (count != 2) {
            result_add(result, "ERR ARGS");
            return;
        }
        team_lines(match, tokens[1], result);
        return;
    }
    if (strcmp(cmd, "RANK") == 0) {
        if (!match->init) {
            result_add(result, "ERR NOINIT");
            return;
        }
        if (count > 2) {
            result_add(result, "ERR ARGS");
            return;
        }
        const char *text = count == 2 ? tokens[1] : "5";
        rank_lines(match, text, result);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (!match->init) {
            result_add(result, "ERR NOINIT");
            return;
        }
        if (count != 1) {
            result_add(result, "ERR ARGS");
            return;
        }
        stats_lines(match, result);
        return;
    }
    result_add(result, "ERR CMD");
}

int main(void) {
    Match match;
    new_match(&match);
    Record stack[MAX_HISTORY];
    int depth = 0;
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][MAX_TOKEN];
        int count = split_tokens(line, tokens);
        if (count == 0) {
            continue;
        }
        char cmd[MAX_TOKEN];
        upper_word(tokens[0], cmd);
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        Result result;
        result_init(&result);
        dispatch(tokens, count, &match, stack, &depth, &result);
        for (int i = 0; i < result.count; i++) {
            printf("%s\n", result.lines[i]);
        }
    }
    return 0;
}
