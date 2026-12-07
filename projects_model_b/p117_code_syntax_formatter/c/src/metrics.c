#include "common.h"

static bool only_closing_brace(const char *line) {
    int index = 0;
    while (line[index] != '\0' && isspace((unsigned char)line[index])) {
        index += 1;
    }
    if (line[index] != '}') {
        return false;
    }
    index += 1;
    while (line[index] != '\0' && isspace((unsigned char)line[index])) {
        index += 1;
    }
    return line[index] == '\0';
}

void met_normalize(const char *text, char *out, size_t capacity) {
    char compact[MAX_CODE + 1];
    size_t length = 0;
    for (size_t index = 0; text[index] != '\0' && length < MAX_CODE; index += 1) {
        if (!isspace((unsigned char)text[index])) {
            compact[length++] = text[index];
        }
    }
    compact[length] = '\0';
    const char *keywords[] = {"if", "for", "while", "switch", "return", NULL};
    for (int index = 0; keywords[index] != NULL; index += 1) {
        size_t keyword_length = strlen(keywords[index]);
        if (strncmp(compact, keywords[index], keyword_length) == 0 &&
            compact[keyword_length] == '(') {
            snprintf(out, capacity, "%s %s", keywords[index], compact + keyword_length);
            return;
        }
    }
    snprintf(out, capacity, "%s", compact);
}

static StatusCode emit_line(FormatResult *result, int indent_width, int depth,
                            const char *text) {
    if (result->count >= MAX_LINES) {
        return ST_EMPTY;
    }
    int padding = indent_width * depth;
    snprintf(result->lines[result->count], MAX_RENDER, "%*s%s", padding, "", text);
    result->count += 1;
    return ST_OK;
}

static StatusCode flush_buffer(FormatResult *result, int indent_width, int depth,
                               char *buffer, const char *suffix) {
    char text[MAX_CODE + 2];
    char combined[MAX_CODE + 4];
    met_normalize(buffer, text, sizeof(text));
    buffer[0] = '\0';
    if (text[0] != '\0') {
        snprintf(combined, sizeof(combined), "%s%s", text, suffix);
        return emit_line(result, indent_width, depth, combined);
    }
    if (suffix[0] != '\0') {
        return emit_line(result, indent_width, depth, suffix);
    }
    return ST_OK;
}

StatusCode met_format(const char *code, int indent_width, FormatResult *result) {
    memset(result, 0, sizeof(*result));
    char buffer[MAX_CODE + 1];
    size_t length = 0;
    int depth = 0;
    int max_depth = 0;
    buffer[0] = '\0';
    for (size_t index = 0; code[index] != '\0'; index += 1) {
        char character = code[index];
        if (character == '{') {
            char text[MAX_CODE + 1];
            met_normalize(buffer, text, sizeof(text));
            buffer[0] = '\0';
            length = 0;
            if (strcmp(text, "else") == 0 && result->count > 0 &&
                only_closing_brace(result->lines[result->count - 1])) {
                strncat(result->lines[result->count - 1], " else {",
                        MAX_RENDER - strlen(result->lines[result->count - 1]) - 1);
            } else {
                char combined[MAX_CODE + 4];
                if (text[0] != '\0') {
                    snprintf(combined, sizeof(combined), "%s {", text);
                } else {
                    snprintf(combined, sizeof(combined), "{");
                }
                StatusCode status = emit_line(result, indent_width, depth, combined);
                if (status != ST_OK) return status;
            }
            depth += 1;
            if (depth > max_depth) max_depth = depth;
        } else if (character == '}') {
            StatusCode status = flush_buffer(result, indent_width, depth, buffer, "");
            if (status != ST_OK) return status;
            length = 0;
            if (depth > 0) depth -= 1;
            status = emit_line(result, indent_width, depth, "}");
            if (status != ST_OK) return status;
        } else if (character == ';') {
            StatusCode status = flush_buffer(result, indent_width, depth, buffer, ";");
            if (status != ST_OK) return status;
            length = 0;
        } else if (length < MAX_CODE) {
            buffer[length++] = character;
            buffer[length] = '\0';
        }
    }
    StatusCode status = flush_buffer(result, indent_width, depth, buffer, "");
    if (status != ST_OK) return status;
    int score = 100 - 3 * (result->count - 1) - 5 * max_depth
                - (int)(strlen(code) / 20);
    if (score < 0) score = 0;
    if (score > 100) score = 100;
    result->depth = max_depth;
    result->score = score;
    return ST_OK;
}

static int compare_ints(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    return (first > second) - (first < second);
}

void met_summarize(const Document *docs, int count, GradeStats *stats) {
    memset(stats, 0, sizeof(*stats));
    if (count <= 0) {
        return;
    }
    int scores[MAX_DOCS];
    for (int index = 0; index < count; index += 1) {
        scores[index] = docs[index].score;
    }
    qsort(scores, (size_t)count, sizeof(int), compare_ints);
    int middle = count / 2;
    int median = scores[middle];
    if (count % 2 == 0) {
        median = (scores[middle - 1] + scores[middle]) / 2;
    }
    int total = 0;
    int high = 0;
    for (int index = 0; index < count; index += 1) {
        total += scores[index];
        if (scores[index] >= 80) high += 1;
    }
    stats->count = count;
    stats->mean = total / count;
    stats->median = median;
    stats->maximum = scores[count - 1];
    stats->high = high;
}

void met_render_format(const Document *document, const FormatResult *result) {
    printf("OK FORMAT id=%s rev=%d score=%d grade=%s lines=%d depth=%d\n",
           document->ident, document->revision, document->score,
           document->grade, document->lines, document->depth);
    printf("BEGIN %s\n", document->ident);
    for (int index = 0; index < result->count; index += 1) {
        printf("| %s\n", result->lines[index]);
    }
    printf("END %s\n", document->ident);
}

void met_render_leaderboard(const Document *docs, int count, const GradeStats *stats) {
    printf("OK LEADERBOARD matched=%d shown=%d mean=%d median=%d max=%d high=%d\n",
           stats->count, count, stats->mean, stats->median, stats->maximum, stats->high);
    for (int index = 0; index < count; index += 1) {
        printf("# %d id=%s lang=%s score=%d grade=%s lines=%d depth=%d\n",
               index + 1, docs[index].ident, docs[index].lang, docs[index].score,
               docs[index].grade, docs[index].lines, docs[index].depth);
    }
}
