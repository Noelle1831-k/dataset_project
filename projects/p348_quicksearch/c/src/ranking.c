#include "app.h"

void ascii_lower(const char *text, char *dest) {
    int i = 0;
    while (text[i] != '\0') {
        char ch = text[i];
        if (ch >= 'A' && ch <= 'Z') {
            dest[i] = (char)(ch - 'A' + 'a');
        } else {
            dest[i] = ch;
        }
        ++i;
    }
    dest[i] = '\0';
}

int count_occurrences(const char *haystack, const char *needle) {
    int count = 0;
    size_t step = strlen(needle);
    const char *pos = haystack;
    while (step > 0) {
        const char *found = strstr(pos, needle);
        if (found == NULL) {
            break;
        }
        count += 1;
        pos = found + step;
    }
    return count;
}

int book_relevance(const Book *book, const char *needle) {
    char title[TITLE_MAX + 1];
    char author[AUTHOR_MAX + 1];
    char summary[SUMMARY_MAX + 1];
    ascii_lower(book->title, title);
    ascii_lower(book->author, author);
    ascii_lower(book->summary, summary);
    int title_hits = count_occurrences(title, needle);
    int author_hits = count_occurrences(author, needle);
    int summary_hits = count_occurrences(summary, needle);
    return title_hits * 5 + author_hits * 3 + summary_hits * 2;
}

static int compare_matches(const void *left_ptr, const void *right_ptr) {
    const Match *left = (const Match *)left_ptr;
    const Match *right = (const Match *)right_ptr;
    if (left->relevance != right->relevance) {
        return right->relevance - left->relevance;
    }
    if (left->book.score != right->book.score) {
        return right->book.score - left->book.score;
    }
    if (left->book.id < right->book.id) {
        return -1;
    }
    if (left->book.id > right->book.id) {
        return 1;
    }
    return 0;
}

void sort_matches(MatchList *matches) {
    qsort(matches->items, (size_t)matches->count, sizeof(Match), compare_matches);
}

static int compare_books(const void *left_ptr, const void *right_ptr) {
    const Book *left = (const Book *)left_ptr;
    const Book *right = (const Book *)right_ptr;
    if (left->year != right->year) {
        return left->year - right->year;
    }
    if (left->id < right->id) {
        return -1;
    }
    if (left->id > right->id) {
        return 1;
    }
    return 0;
}

void sort_books(BookList *books) {
    qsort(books->items, (size_t)books->count, sizeof(Book), compare_books);
}
