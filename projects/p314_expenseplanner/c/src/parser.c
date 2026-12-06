#include "app.h"

static int split_tokens(char *text, char **tokens, int capacity) {
    int count = 0;
    char *start = NULL;
    char *cursor = text;
    while (*cursor != '\0') {
        if (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            if (start != NULL) {
                *cursor = '\0';
                if (count < capacity) {
                    tokens[count] = start;
                    count += 1;
                }
                start = NULL;
            }
        } else if (start == NULL) {
            start = cursor;
        }
        cursor += 1;
    }
    if (start != NULL && count < capacity) {
        tokens[count] = start;
        count += 1;
    }
    return count;
}

static void uppercase_word(char *word) {
    int index = 0;
    while (word[index] != '\0') {
        if (word[index] >= 'a' && word[index] <= 'z') {
            word[index] = (char)(word[index] - 32);
        }
        index += 1;
    }
}

bool parse_long_long(const char *token, long long *value) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    int index = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    long long parsed = 0;
    while (token[index] != '\0') {
        char digit_char = token[index];
        if (digit_char < '0' || digit_char > '9') {
            return false;
        }
        int digit = digit_char - '0';
        if (parsed > (LLONG_MAX - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
        index += 1;
    }
    *value = parsed * sign;
    return true;
}

bool normalize_category(const char *token, char *output, bool allow_all) {
    size_t length = strlen(token);
    if (length == 0 || length > EP_MAX_CATEGORY_LENGTH) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char character = token[index];
        if (character >= 'A' && character <= 'Z') {
            character = (char)(character + 32);
        }
        if (index == 0) {
            if (!((character >= 'a' && character <= 'z') ||
                  (character >= '0' && character <= '9'))) {
                return false;
            }
        } else if (!((character >= 'a' && character <= 'z') ||
                     (character >= '0' && character <= '9') ||
                     character == '_' || character == '-')) {
            return false;
        }
        output[index] = character;
    }
    output[length] = '\0';
    if (strcmp(output, "all") == 0) {
        if (allow_all) {
            strcpy(output, "ALL");
            return true;
        }
        return false;
    }
    return true;
}

static Command make_error(int code) {
    Command command;
    memset(&command, 0, sizeof(command));
    command.op = EP_OP_ERROR;
    command.error = code;
    return command;
}

static Command make_operation(int operation) {
    Command command;
    memset(&command, 0, sizeof(command));
    command.op = operation;
    return command;
}

const char *error_name(int code) {
    if (code == EP_ERR_ARG) {
        return "ARG";
    }
    if (code == EP_ERR_RANGE) {
        return "RANGE";
    }
    if (code == EP_ERR_DUP_ID) {
        return "DUP_ID";
    }
    if (code == EP_ERR_NOT_FOUND) {
        return "NOT_FOUND";
    }
    if (code == EP_ERR_HISTORY_EMPTY) {
        return "HISTORY_EMPTY";
    }
    return "CMD";
}

void emit_error(int code) {
    printf("ERR %s\n", error_name(code));
}

static int classify_word(const char *word) {
    if (strcmp(word, "ADD") == 0) {
        return EP_OP_ADD;
    }
    if (strcmp(word, "UPDATE") == 0) {
        return EP_OP_UPDATE;
    }
    if (strcmp(word, "DELETE") == 0) {
        return EP_OP_DELETE;
    }
    if (strcmp(word, "BUDGET") == 0) {
        return EP_OP_BUDGET;
    }
    if (strcmp(word, "QUERY") == 0) {
        return EP_OP_QUERY;
    }
    if (strcmp(word, "TOP") == 0) {
        return EP_OP_TOP;
    }
    if (strcmp(word, "REPORT") == 0) {
        return EP_OP_REPORT;
    }
    if (strcmp(word, "UNDO") == 0) {
        return EP_OP_UNDO;
    }
    if (strcmp(word, "QUIT") == 0) {
        return EP_OP_QUIT;
    }
    return EP_OP_ERROR;
}

Command parse_line(const char *line) {
    char copy[1024];
    char *tokens[8];
    strcpy(copy, line);
    int count = split_tokens(copy, tokens, 8);
    if (count == 0) {
        return make_operation(EP_OP_EMPTY);
    }
    uppercase_word(tokens[0]);
    int operation = classify_word(tokens[0]);
    if (operation == EP_OP_ERROR) {
        return make_error(EP_ERR_CMD);
    }
    if (operation == EP_OP_QUIT || operation == EP_OP_UNDO) {
        if (count != 1) {
            return make_error(EP_ERR_ARG);
        }
        return make_operation(operation);
    }
    if (operation == EP_OP_ADD || operation == EP_OP_UPDATE) {
        if (count != 5) {
            return make_error(EP_ERR_ARG);
        }
        Command command = make_operation(operation);
        long long id = 0;
        long long amount = 0;
        long long day = 0;
        if (!parse_long_long(tokens[1], &id) ||
            !normalize_category(tokens[2], command.category, false) ||
            !parse_long_long(tokens[3], &amount) ||
            !parse_long_long(tokens[4], &day)) {
            return make_error(EP_ERR_ARG);
        }
        if (id < 1 || id > EP_MAX_ID || amount < 0 || amount > EP_MAX_AMOUNT) {
            return make_error(EP_ERR_RANGE);
        }
        if (day < 0 || day > EP_MAX_DAY) {
            return make_error(EP_ERR_RANGE);
        }
        command.id = (int)id;
        command.amount = amount;
        command.day = (int)day;
        return command;
    }
    if (operation == EP_OP_DELETE) {
        if (count != 2) {
            return make_error(EP_ERR_ARG);
        }
        long long id = 0;
        if (!parse_long_long(tokens[1], &id)) {
            return make_error(EP_ERR_ARG);
        }
        if (id < 1 || id > EP_MAX_ID) {
            return make_error(EP_ERR_RANGE);
        }
        Command command = make_operation(EP_OP_DELETE);
        command.id = (int)id;
        return command;
    }
    if (operation == EP_OP_BUDGET) {
        if (count != 3) {
            return make_error(EP_ERR_ARG);
        }
        Command command = make_operation(EP_OP_BUDGET);
        long long limit = 0;
        if (!normalize_category(tokens[1], command.category, false) ||
            !parse_long_long(tokens[2], &limit)) {
            return make_error(EP_ERR_ARG);
        }
        if (limit < 0 || limit > EP_MAX_LIMIT) {
            return make_error(EP_ERR_RANGE);
        }
        command.limit = limit;
        return command;
    }
    if (operation == EP_OP_QUERY || operation == EP_OP_TOP) {
        if (count != 4) {
            return make_error(EP_ERR_ARG);
        }
        Command command = make_operation(operation);
        long long count_value = 0;
        long long start = 0;
        long long end = 0;
        if (operation == EP_OP_QUERY) {
            if (!normalize_category(tokens[1], command.category, true)) {
                return make_error(EP_ERR_ARG);
            }
        } else {
            strcpy(command.category, "ALL");
            if (!parse_long_long(tokens[1], &count_value)) {
                return make_error(EP_ERR_ARG);
            }
        }
        if (!parse_long_long(tokens[2], &start) ||
            !parse_long_long(tokens[3], &end)) {
            return make_error(EP_ERR_ARG);
        }
        if (operation == EP_OP_TOP &&
            (count_value < 1 || count_value > EP_MAX_K)) {
            return make_error(EP_ERR_RANGE);
        }
        if (start < 0 || start > EP_MAX_DAY || end < 0 || end > EP_MAX_DAY) {
            return make_error(EP_ERR_RANGE);
        }
        if (start > end) {
            return make_error(EP_ERR_RANGE);
        }
        command.start = (int)start;
        command.end = (int)end;
        command.k = (int)count_value;
        return command;
    }
    if (operation == EP_OP_REPORT) {
        if (count != 3) {
            return make_error(EP_ERR_ARG);
        }
        long long start = 0;
        long long end = 0;
        if (!parse_long_long(tokens[1], &start) ||
            !parse_long_long(tokens[2], &end)) {
            return make_error(EP_ERR_ARG);
        }
        if (start < 0 || start > EP_MAX_DAY || end < 0 || end > EP_MAX_DAY) {
            return make_error(EP_ERR_RANGE);
        }
        if (start > end) {
            return make_error(EP_ERR_RANGE);
        }
        Command command = make_operation(EP_OP_REPORT);
        command.start = (int)start;
        command.end = (int)end;
        return command;
    }
    return make_error(EP_ERR_CMD);
}
