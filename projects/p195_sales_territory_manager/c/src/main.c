#include "app.h"

#include <ctype.h>

static void err(const char *code) {
    printf("ERR %s\n", code);
}

static void do_undo(Store *st, History *h, const char *rest) {
    char fields[MAX_FIELDS][MAX_FIELD_LEN];
    char tail[MAX_TAIL_LEN];
    int count = prs_split_fields(rest, 1, fields, MAX_FIELDS, tail, MAX_TAIL_LEN);
    long long want = 1;
    long long replayed = 0;
    if (count > 1 || (count == 1 && tail[0] != '\0')) {
        err("ARGS");
        return;
    }
    if (count == 1) {
        if (!prs_parse_non_negative(fields[0], &want)) {
            err("ARGS");
            return;
        }
        if (want < 1) {
            err("DOMAIN");
            return;
        }
    }
    if (!hist_undo(h, st, want, &replayed)) {
        err("NOHIST");
        return;
    }
    printf("OK UNDO %lld\n", replayed);
}

static void upper_cmd(char *cmd) {
    int i = 0;
    while (cmd[i] != '\0') {
        cmd[i] = (char)toupper((unsigned char)cmd[i]);
        i += 1;
    }
}

static int dispatch(Store *st, History *h, const char *cmd, const char *rest) {
    if (strcmp(cmd, "ADD_REP") == 0) {
        mut_add_rep(st, h, rest);
    } else if (strcmp(cmd, "ADD_TERR") == 0) {
        mut_add_terr(st, h, rest);
    } else if (strcmp(cmd, "ASSIGN") == 0) {
        mut_assign(st, h, rest);
    } else if (strcmp(cmd, "RECORD") == 0) {
        mut_record(st, h, rest);
    } else if (strcmp(cmd, "UNASSIGN") == 0) {
        mut_unassign(st, h, rest);
    } else if (strcmp(cmd, "SET_ACTIVE") == 0) {
        mut_set_active(st, h, rest);
    } else if (strcmp(cmd, "DEL_REP") == 0) {
        mut_del_rep(st, h, rest);
    } else if (strcmp(cmd, "QUERY") == 0) {
        qry_cmd(st, rest);
    } else if (strcmp(cmd, "RANK") == 0) {
        rank_cmd(st, rest);
    } else if (strcmp(cmd, "STATS") == 0) {
        ana_stats(st, rest);
    } else if (strcmp(cmd, "UNDO") == 0) {
        do_undo(st, h, rest);
    } else if (strcmp(cmd, "QUIT") == 0) {
        return 0;
    } else {
        err("SYNTAX");
    }
    return 1;
}

int main(void) {
    Store st;
    History hist;
    char line[640];
    store_init(&st);
    hist_init(&hist);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char cmd[MAX_CMD_LEN];
        char rest[MAX_TAIL_LEN];
        size_t len = strlen(line);
        int keep_going = 1;
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[len - 1] = '\0';
            len -= 1;
        }
        prs_head_rest(line, cmd, MAX_CMD_LEN, rest, MAX_TAIL_LEN);
        if (cmd[0] == '\0') {
            continue;
        }
        upper_cmd(cmd);
        keep_going = dispatch(&st, &hist, cmd, rest);
        if (!keep_going) {
            break;
        }
    }
    hist_free(&hist);
    store_free(&st);
    return 0;
}
