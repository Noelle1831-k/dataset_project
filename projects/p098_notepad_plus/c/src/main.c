#include "app.h"

#define LINE_LIMIT 16384

static int parse_id(const char *token, int *value) {
    if (!parse_uint(token, value)) {
        return 0;
    }
    return *value > 0;
}

void dispatch(Workspace *workspace, History *history, const char *line) {
    char command[64];
    char work[LINE_LIMIT];
    char *fields[6];
    int rest_index = 0;
    int doc_id = 0;
    int pos = 0;
    int start = 0;
    int end = 0;
    int count = 0;
    Status status = STATUS_OK;
    memcpy(work, line, strlen(line) + 1);
    if (!first_token(line, command, 64)) {
        printf("ERR CMD\n");
        return;
    }
    if (strcmp(command, "OPEN") == 0) {
        if (!fixed_fields(work, 3, fields, 6)) {
            printf("ERR ARG\n");
            return;
        }
        if (!parse_id(fields[1], &doc_id)) {
            printf("ERR ID\n");
            return;
        }
        status = command_open(workspace, history, doc_id, fields[2]);
        if (status == STATUS_OK) {
            printf("OK OPEN %d %s\n", doc_id, fields[2]);
        } else {
            printf("%s\n", status_code(status));
        }
        return;
    }
    if (strcmp(command, "WRITE") == 0) {
        if (!split_fields(work, 3, fields, 6, &rest_index)) {
            printf("ERR ARG\n");
            return;
        }
        if (!parse_id(fields[1], &doc_id)) {
            printf("ERR ID\n");
            return;
        }
        if (!parse_uint(fields[2], &pos)) {
            printf("ERR ARG\n");
            return;
        }
        status = command_write(workspace, history, doc_id, pos, work + rest_index, &count);
        if (status == STATUS_OK) {
            printf("OK WRITE %d %d %d\n", doc_id, pos, count);
        } else {
            printf("%s\n", status_code(status));
        }
        return;
    }
    if (strcmp(command, "ERASE") == 0) {
        if (!fixed_fields(work, 3, fields, 6)) {
            printf("ERR ARG\n");
            return;
        }
        if (!parse_id(fields[1], &doc_id)) {
            printf("ERR ID\n");
            return;
        }
        if (!parse_uint(fields[2], &pos)) {
            printf("ERR ARG\n");
            return;
        }
        status = command_erase(workspace, history, doc_id, pos, &count);
        if (status == STATUS_OK) {
            printf("OK ERASE %d %d %d\n", doc_id, pos, count);
        } else {
            printf("%s\n", status_code(status));
        }
        return;
    }
    if (strcmp(command, "REPLACE") == 0) {
        if (!fixed_fields(work, 6, fields, 6)) {
            printf("ERR ARG\n");
            return;
        }
        if (!parse_id(fields[1], &doc_id)) {
            printf("ERR ID\n");
            return;
        }
        if (!parse_uint(fields[2], &start) || !parse_uint(fields[3], &end)) {
            printf("ERR ARG\n");
            return;
        }
        status = command_replace(workspace, history, doc_id, start, end, fields[4], fields[5], &count);
        if (status == STATUS_OK) {
            printf("OK REPLACE %d %d\n", doc_id, count);
        } else {
            printf("%s\n", status_code(status));
        }
        return;
    }
    if (strcmp(command, "SEARCH") == 0) {
        Doc *doc = NULL;
        SearchResult found;
        if (!fixed_fields(work, 3, fields, 6)) {
            printf("ERR ARG\n");
            return;
        }
        if (!parse_id(fields[1], &doc_id)) {
            printf("ERR ID\n");
            return;
        }
        doc = workspace_find(workspace, doc_id);
        if (doc == NULL) {
            printf("ERR NOENT\n");
            return;
        }
        if (fields[2][0] == '\0') {
            printf("ERR EMPTY\n");
            return;
        }
        found = search_doc(doc, fields[2]);
        printf("OK SEARCH %d %d %d %d\n", doc_id, found.total, found.line, found.col);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        Doc *doc = NULL;
        if (!fixed_fields(work, 2, fields, 6)) {
            printf("ERR ARG\n");
            return;
        }
        if (!parse_id(fields[1], &doc_id)) {
            printf("ERR ID\n");
            return;
        }
        doc = workspace_find(workspace, doc_id);
        if (doc == NULL) {
            printf("ERR NOENT\n");
            return;
        }
        print_stats(doc);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        int limit = 0;
        int shown = 0;
        int index = 0;
        RankRow *rows = NULL;
        if (!fixed_fields(work, 2, fields, 6)) {
            printf("ERR ARG\n");
            return;
        }
        if (!parse_uint(fields[1], &limit) || limit <= 0) {
            printf("ERR RANK\n");
            return;
        }
        if (workspace->count > 0) {
            rows = (RankRow *)malloc(sizeof(RankRow) * (size_t)workspace->count);
            if (rows == NULL) {
                printf("ERR RANK\n");
                return;
            }
        }
        shown = rank_docs(workspace, limit, rows, workspace->count);
        printf("OK RANK %d\n", shown);
        while (index < shown) {
            printf("%d %d %s\n", rows[index].doc_id, rows[index].score, rows[index].title);
            index += 1;
        }
        free(rows);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        int steps = 0;
        if (!fixed_fields(work, 2, fields, 6)) {
            printf("ERR ARG\n");
            return;
        }
        if (!parse_uint(fields[1], &steps) || steps <= 0) {
            printf("ERR ARG\n");
            return;
        }
        if (history_depth(history) == 0) {
            printf("ERR UNDO\n");
            return;
        }
        printf("OK UNDO %d\n", history_undo(history, workspace, steps));
        return;
    }
    printf("ERR CMD\n");
}

int run_engine(void) {
    Workspace workspace;
    History history;
    char line[LINE_LIMIT];
    workspace_init(&workspace);
    history_init(&history);
    while (fgets(line, LINE_LIMIT, stdin) != NULL) {
        char command[64];
        char check[LINE_LIMIT];
        char *fields[2];
        strip_eol(line);
        if (line_blank(line)) {
            continue;
        }
        if (first_token(line, command, 64) && strcmp(command, "QUIT") == 0) {
            memcpy(check, line, strlen(line) + 1);
            if (!fixed_fields(check, 1, fields, 2)) {
                printf("ERR ARG\n");
                continue;
            }
            break;
        }
        dispatch(&workspace, &history, line);
    }
    history_free(&history);
    workspace_free(&workspace);
    return 0;
}

int main(void) {
    return run_engine();
}
