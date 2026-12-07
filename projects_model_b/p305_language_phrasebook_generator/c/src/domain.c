#include "common.h"

void dom_make_book(Book *book, const char *id, int level, const char *goal) {
    memset(book, 0, sizeof(*book));
    strncpy(book->id, id, sizeof(book->id) - 1);
    strncpy(book->goal, goal, sizeof(book->goal) - 1);
    book->level = level;
    book->nphrases = 0;
    book->next_pid = 1;
}

void dom_copy_book(Book *dest, const Book *source) {
    *dest = *source;
}

bool dom_is_category(const char *value) {
    return strcmp(value, "greet") == 0 || strcmp(value, "dine") == 0 ||
           strcmp(value, "transit") == 0 || strcmp(value, "shop") == 0 ||
           strcmp(value, "help") == 0;
}

bool dom_is_goal(const char *value) {
    return strcmp(value, "travel") == 0 || strcmp(value, "study") == 0 ||
           strcmp(value, "work") == 0 || strcmp(value, "daily") == 0;
}

Phrase *dom_find_phrase(Book *book, int pid) {
    for (int i = 0; i < book->nphrases; i++) {
        if (book->phrases[i].pid == pid) return &book->phrases[i];
    }
    return NULL;
}
