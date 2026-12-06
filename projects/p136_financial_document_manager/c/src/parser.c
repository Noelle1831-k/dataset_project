#include "app.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

char *trim_line(char *line) {
    int begin = 0;
    int end = (int)strlen(line);
    while (begin < end && is_space(line[begin])) {
        begin += 1;
    }
    while (end > begin && is_space(line[end - 1])) {
        end -= 1;
    }
    line[end] = '\0';
    return line + begin;
}

int tokenize_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    int index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && is_space(line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = line + index;
        }
        count += 1;
        while (line[index] != '\0' && !is_space(line[index])) {
            index += 1;
        }
        if (line[index] != '\0') {
            line[index] = '\0';
            index += 1;
        }
    }
    if (count > max_tokens) {
        return max_tokens;
    }
    return count;
}

bool parse_int(const char *token, int *value) {
    int start = 0;
    int sign = 1;
    int digits = 0;
    long long total = 0;
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    if (token[0] == '-') {
        sign = -1;
        start = 1;
    }
    digits = (int)strlen(token) - start;
    if (digits < 1 || digits > 10) {
        return false;
    }
    while (token[start] != '\0') {
        char ch = token[start];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        start += 1;
    }
    total *= sign;
    if (total < -2147483648LL || total > 2147483647LL) {
        return false;
    }
    *value = (int)total;
    return true;
}

static bool ascii_word(const char *token, int max_length) {
    int length = 0;
    if (token == NULL) {
        return false;
    }
    length = (int)strlen(token);
    if (length < 1 || length > max_length) {
        return false;
    }
    for (int index = 0; index < length; index += 1) {
        char ch = token[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_id(const char *token) {
    return ascii_word(token, MAX_ID_LEN);
}

bool valid_tag(const char *token) {
    return ascii_word(token, MAX_TAG_LEN);
}

static bool leap_year(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

bool valid_date(const char *token) {
    int value = 0;
    int year = 0;
    int month = 0;
    int day = 0;
    int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (token == NULL || strlen(token) != 8) {
        return false;
    }
    if (!parse_int(token, &value)) {
        return false;
    }
    if (value < 20000101 || value > 21001231) {
        return false;
    }
    year = value / 10000;
    month = (value / 100) % 100;
    day = value % 100;
    if (month < 1 || month > 12) {
        return false;
    }
    if (leap_year(year)) {
        days[1] = 29;
    }
    return day >= 1 && day <= days[month - 1];
}

bool parse_type(const char *token, DocType *dtype) {
    if (strcmp(token, "INVOICE") == 0) {
        *dtype = TYPE_INVOICE;
    } else if (strcmp(token, "RECEIPT") == 0) {
        *dtype = TYPE_RECEIPT;
    } else if (strcmp(token, "PAYMENT") == 0) {
        *dtype = TYPE_PAYMENT;
    } else if (strcmp(token, "TAX") == 0) {
        *dtype = TYPE_TAX;
    } else {
        return false;
    }
    return true;
}

bool parse_type_or_all(const char *token, bool *is_all, DocType *dtype) {
    if (strcmp(token, "ALL") == 0) {
        *is_all = true;
        return true;
    }
    *is_all = false;
    return parse_type(token, dtype);
}

bool valid_amount(const char *token, int *amount) {
    if (!parse_int(token, amount)) {
        return false;
    }
    return *amount >= 0 && *amount <= MAX_AMOUNT;
}

bool valid_k(const char *token, int *k) {
    if (!parse_int(token, k)) {
        return false;
    }
    return *k >= 1 && *k <= 1000;
}

const char *type_name(DocType dtype) {
    if (dtype == TYPE_INVOICE) {
        return "INVOICE";
    }
    if (dtype == TYPE_RECEIPT) {
        return "RECEIPT";
    }
    if (dtype == TYPE_PAYMENT) {
        return "PAYMENT";
    }
    return "TAX";
}
