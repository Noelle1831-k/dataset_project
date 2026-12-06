#include "app.h"

static const char *POSITIVE[] = {"love", "joy", "hope", "light", "smile", "dream",
                                 "happy", "shine", "heart", "free", "strong", "rise",
                                 "sun", "gold", "sweet", "good"};
static const char *NEGATIVE[] = {"cry", "pain", "fear", "hate", "dark", "lost",
                                 "lonely", "break", "tears", "cold", "fall", "sad",
                                 "hurt", "empty", "shadow", "death"};

static int compare_int(const void *left, const void *right);

static int in_list(const char *word, const char **list, int count) {
    int index;
    for (index = 0; index < count; index += 1) {
        if (strcmp(word, list[index]) == 0) {
            return 1;
        }
    }
    return 0;
}

static const char *last_word(const char *line) {
    const char *space = strrchr(line, ' ');
    if (space == NULL) {
        return line;
    }
    return space + 1;
}

void analytics_median(const Song *song, int *value) {
    int lengths[MAX_LINES];
    int count = 0;
    int index;
    for (index = 0; index < song->line_count; index += 1) {
        char copy[MAX_TEXT];
        char *token;
        int words = 0;
        snprintf(copy, MAX_TEXT, "%s", song->lines[index]);
        token = strtok(copy, " ");
        while (token != NULL) {
            words += 1;
            token = strtok(NULL, " ");
        }
        lengths[count] = words;
        count += 1;
    }
    if (count == 0) {
        *value = 0;
        return;
    }
    qsort(lengths, (size_t)count, sizeof(int), compare_int);
    int middle = count / 2;
    if (count % 2 == 1) {
        *value = lengths[middle];
    } else {
        *value = (lengths[middle - 1] + lengths[middle]) / 2;
    }
}

static int compare_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

void analytics_sentiment(const Song *song, int *value) {
    int score = 0;
    int line_index;
    for (line_index = 0; line_index < song->line_count; line_index += 1) {
        char copy[MAX_TEXT];
        char *token;
        snprintf(copy, MAX_TEXT, "%s", song->lines[line_index]);
        token = strtok(copy, " ");
        while (token != NULL) {
            if (in_list(token, POSITIVE, (int)(sizeof(POSITIVE) / sizeof(POSITIVE[0]))) > 0) {
                score += 1;
            } else if (in_list(token, NEGATIVE,
                               (int)(sizeof(NEGATIVE) / sizeof(NEGATIVE[0]))) > 0) {
                score -= 1;
            }
            token = strtok(NULL, " ");
        }
    }
    *value = score;
}

char analytics_label(int index) {
    if (index < 26) {
        return (char)('A' + index);
    }
    if (index < 52) {
        return (char)('a' + index - 26);
    }
    return '#';
}

void analytics_rhyme(const Song *song, char *out, int cap) {
    char keys[MAX_LINES][3];
    char labels[MAX_LINES + 1];
    int key_count = 0;
    int line_index;
    for (line_index = 0; line_index < song->line_count; line_index += 1) {
        const char *last = last_word(song->lines[line_index]);
        char key[3];
        int length = (int)strlen(last);
        int found = -1;
        int index;
        if (length >= 2) {
            key[0] = last[length - 2];
            key[1] = last[length - 1];
            key[2] = '\0';
        } else {
            snprintf(key, sizeof(key), "%s", last);
        }
        for (index = 0; index < key_count; index += 1) {
            if (strcmp(keys[index], key) == 0) {
                found = index;
                break;
            }
        }
        if (found < 0) {
            found = key_count;
            snprintf(keys[key_count], sizeof(keys[key_count]), "%s", key);
            key_count += 1;
        }
        labels[line_index] = analytics_label(found);
    }
    labels[song->line_count] = '\0';
    if (song->line_count == 0) {
        snprintf(out, (size_t)cap, "-");
    } else {
        snprintf(out, (size_t)cap, "%s", labels);
    }
}

void analytics_report(const Song *song, int limit, FILE *stream) {
    WordCount words[MAX_UNIQUE];
    char rhyme[MAX_LINES + 1];
    int unique;
    int total;
    int average;
    int sentiment;
    int median;
    int longest = 0;
    int available;
    int index;
    const char *tone = "neutral";
    unique = ranking_collect(song, words, MAX_UNIQUE);
    total = ranking_total_words(song);
    average = song->line_count == 0 ? 0 : total / song->line_count;
    analytics_sentiment(song, &sentiment);
    analytics_median(song, &median);
    analytics_rhyme(song, rhyme, MAX_LINES + 1);
    ranking_sort(words, unique);
    for (index = 0; index < song->line_count; index += 1) {
        char copy[MAX_TEXT];
        char *token;
        int length = 0;
        snprintf(copy, MAX_TEXT, "%s", song->lines[index]);
        token = strtok(copy, " ");
        while (token != NULL) {
            length += 1;
            token = strtok(NULL, " ");
        }
        if (length > longest) {
            longest = length;
        }
    }
    if (sentiment > 0) {
        tone = "positive";
    } else if (sentiment < 0) {
        tone = "negative";
    }
    available = unique < limit ? unique : limit;
    fprintf(stream, "REPORT %s\n", song->id);
    fprintf(stream, "LINES %d\n", song->line_count);
    fprintf(stream, "WORDS %d\n", total);
    fprintf(stream, "UNIQUE %d\n", unique);
    fprintf(stream, "AVG %d\n", average);
    fprintf(stream, "MEDIAN %d\n", median);
    fprintf(stream, "LONGEST %d\n", longest);
    fprintf(stream, "SENTIMENT %d\n", sentiment);
    fprintf(stream, "TONE %s\n", tone);
    fprintf(stream, "RHYME %s\n", rhyme);
    fprintf(stream, "TOP %d\n", available);
    for (index = 0; index < available; index += 1) {
        fprintf(stream, "WORD %d %s %d\n", index + 1, words[index].word, words[index].count);
    }
    fprintf(stream, "END\n");
}
