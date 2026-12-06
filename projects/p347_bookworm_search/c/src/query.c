#include "app.h"

int match_text(const char *haystack, const char *needle) {
    char folded[MAX_TEXT_LEN + 1];
    safe_copy(folded, sizeof(folded), haystack);
    lower_inplace(folded);
    return strstr(folded, needle) != NULL;
}

int book_matches(const Book *book, const char *mode, const char *query) {
    int index = 0;
    if (strcmp(mode, "title") == 0) {
        return match_text(book->title, query);
    }
    if (strcmp(mode, "author") == 0) {
        return match_text(book->author, query);
    }
    if (strcmp(mode, "tag") == 0) {
        while (index < book->tag_count) {
            if (strcmp(book->tags[index], query) == 0) {
                return 1;
            }
            index += 1;
        }
        return 0;
    }
    if (strcmp(mode, "any") == 0) {
        if (match_text(book->title, query)) {
            return 1;
        }
        if (match_text(book->author, query)) {
            return 1;
        }
        while (index < book->tag_count) {
            if (strcmp(book->tags[index], query) == 0) {
                return 1;
            }
            index += 1;
        }
        return 0;
    }
    return 0;
}

int search_books(const Store *lib, const char *mode, const char *query, Book *out) {
    int count = 0;
    int index = 0;
    while (index < lib->count) {
        if (book_matches(&lib->books[index], mode, query)) {
            out[count] = lib->books[index];
            count += 1;
        }
        index += 1;
    }
    return count;
}

int filter_by_tag(const Store *lib, const char *tag, Book *out) {
    int count = 0;
    int index = 0;
    while (index < lib->count) {
        const Book *book = &lib->books[index];
        int tagIndex = 0;
        while (tagIndex < book->tag_count) {
            if (strcmp(book->tags[tagIndex], tag) == 0) {
                out[count] = *book;
                count += 1;
                break;
            }
            tagIndex += 1;
        }
        index += 1;
    }
    return count;
}

int select_tag(const Store *lib, const char *tag, Book *out) {
    char lowered[MAX_TAG_LEN + 1];
    if (tag[0] == '\0') {
        store_copy_all(lib, out);
        return store_count(lib);
    }
    safe_copy(lowered, sizeof(lowered), tag);
    lower_inplace(lowered);
    if (!valid_tag(lowered)) {
        return -1;
    }
    return filter_by_tag(lib, lowered, out);
}
