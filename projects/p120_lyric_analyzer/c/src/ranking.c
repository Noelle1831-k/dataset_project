#include "app.h"

int ranking_collect(const Song *song, WordCount *words, int cap) {
    int count = 0;
    int line_index;
    for (line_index = 0; line_index < song->line_count; line_index += 1) {
        char copy[MAX_TEXT];
        char *token;
        snprintf(copy, MAX_TEXT, "%s", song->lines[line_index]);
        token = strtok(copy, " ");
        while (token != NULL) {
            int found = -1;
            int index;
            for (index = 0; index < count; index += 1) {
                if (strcmp(words[index].word, token) == 0) {
                    found = index;
                    break;
                }
            }
            if (found >= 0) {
                words[found].count += 1;
            } else if (count < cap) {
                snprintf(words[count].word, MAX_WORD_LEN, "%s", token);
                words[count].count = 1;
                count += 1;
            }
            token = strtok(NULL, " ");
        }
    }
    return count;
}

int ranking_total_words(const Song *song) {
    int total = 0;
    int line_index;
    for (line_index = 0; line_index < song->line_count; line_index += 1) {
        char copy[MAX_TEXT];
        char *token;
        snprintf(copy, MAX_TEXT, "%s", song->lines[line_index]);
        token = strtok(copy, " ");
        while (token != NULL) {
            total += 1;
            token = strtok(NULL, " ");
        }
    }
    return total;
}

static int compare_words(const void *left, const void *right) {
    const WordCount *a = (const WordCount *)left;
    const WordCount *b = (const WordCount *)right;
    if (a->count != b->count) {
        return b->count - a->count;
    }
    return strcmp(a->word, b->word);
}

void ranking_sort(WordCount *words, int count) {
    qsort(words, (size_t)count, sizeof(WordCount), compare_words);
}
