#include "app.h"

static int is_updatable(const char *field) {
    return strcmp(field, "title") == 0 || strcmp(field, "author") == 0 ||
           strcmp(field, "year") == 0 || strcmp(field, "pages") == 0 ||
           strcmp(field, "rating") == 0 || strcmp(field, "tags") == 0;
}

static void field_text(const Book *book, const char *field, char *out, size_t cap) {
    char tags[MAX_FIELD_LEN];
    if (strcmp(field, "title") == 0) {
        safe_copy(out, cap, book->title);
    } else if (strcmp(field, "author") == 0) {
        safe_copy(out, cap, book->author);
    } else if (strcmp(field, "year") == 0) {
        snprintf(out, cap, "%d", book->year);
    } else if (strcmp(field, "pages") == 0) {
        snprintf(out, cap, "%d", book->pages);
    } else if (strcmp(field, "rating") == 0) {
        snprintf(out, cap, "%d", book->rating);
    } else if (strcmp(field, "tags") == 0) {
        safe_copy(out, cap, tag_str(book, tags));
    } else {
        safe_copy(out, cap, "-");
    }
}

MutationResult add_book(Store *lib, History *hist, const char *rest) {
    MutationResult result;
    FieldList fields;
    ParsedInt year;
    ParsedInt pages;
    ParsedInt rating;
    Book book;
    result.ok = 0;
    result.message[0] = '\0';
    if (!split_fields(rest, 7, &fields)) {
        safe_copy(result.message, sizeof(result.message), ERR_ARG_COUNT);
        return result;
    }
    if (!valid_id(fields.items[0])) {
        safe_copy(result.message, sizeof(result.message), ERR_BAD_ID);
        return result;
    }
    if (store_has(lib, fields.items[0])) {
        safe_copy(result.message, sizeof(result.message), ERR_DUP_ID);
        return result;
    }
    if (store_full(lib)) {
        safe_copy(result.message, sizeof(result.message), ERR_LIMIT);
        return result;
    }
    if (!valid_text(fields.items[1]) || !valid_text(fields.items[2])) {
        safe_copy(result.message, sizeof(result.message), ERR_BAD_VALUE);
        return result;
    }
    year = parse_int(fields.items[3], 1000, 2100);
    if (year.code != OK) {
        safe_copy(result.message, sizeof(result.message), code_error(year.code));
        return result;
    }
    pages = parse_int(fields.items[4], 1, 100000);
    if (pages.code != OK) {
        safe_copy(result.message, sizeof(result.message), code_error(pages.code));
        return result;
    }
    rating = parse_int(fields.items[5], 0, 10000);
    if (rating.code != OK) {
        safe_copy(result.message, sizeof(result.message), code_error(rating.code));
        return result;
    }
    memset(&book, 0, sizeof(book));
    safe_copy(book.id, sizeof(book.id), fields.items[0]);
    safe_copy(book.title, sizeof(book.title), fields.items[1]);
    safe_copy(book.author, sizeof(book.author), fields.items[2]);
    trim_inplace(book.title);
    trim_inplace(book.author);
    book.year = year.value;
    book.pages = pages.value;
    book.rating = rating.value;
    if (!parse_tags(fields.items[6], book.tags, &book.tag_count)) {
        safe_copy(result.message, sizeof(result.message), ERR_BAD_VALUE);
        return result;
    }
    if (!store_insert(lib, &book)) {
        safe_copy(result.message, sizeof(result.message), ERR_LIMIT);
        return result;
    }
    history_record_add(hist, &book);
    result.ok = 1;
    snprintf(result.message, sizeof(result.message), "OK ADD %s", book.id);
    return result;
}

MutationResult update_book(Store *lib, History *hist, const char *rest) {
    MutationResult result;
    FieldList fields;
    Book *book;
    Book old_book;
    FieldValue parsed;
    char old_text[MAX_FIELD_LEN];
    char new_text[MAX_FIELD_LEN];
    int index;
    result.ok = 0;
    result.message[0] = '\0';
    if (!split_fields(rest, 3, &fields)) {
        safe_copy(result.message, sizeof(result.message), ERR_ARG_COUNT);
        return result;
    }
    if (!valid_id(fields.items[0])) {
        safe_copy(result.message, sizeof(result.message), ERR_BAD_ID);
        return result;
    }
    if (!is_updatable(fields.items[1])) {
        safe_copy(result.message, sizeof(result.message), ERR_BAD_FIELD);
        return result;
    }
    book = store_get(lib, fields.items[0]);
    if (book == NULL) {
        safe_copy(result.message, sizeof(result.message), ERR_NOT_FOUND);
        return result;
    }
    field_text(book, fields.items[1], old_text, sizeof(old_text));
    parsed = parse_field(fields.items[1], fields.items[2]);
    if (parsed.code != OK) {
        safe_copy(result.message, sizeof(result.message), code_error(parsed.code));
        return result;
    }
    old_book = *book;
    if (strcmp(fields.items[1], "title") == 0) {
        safe_copy(book->title, sizeof(book->title), parsed.text);
    } else if (strcmp(fields.items[1], "author") == 0) {
        safe_copy(book->author, sizeof(book->author), parsed.text);
    } else if (strcmp(fields.items[1], "year") == 0) {
        book->year = parsed.number;
    } else if (strcmp(fields.items[1], "pages") == 0) {
        book->pages = parsed.number;
    } else if (strcmp(fields.items[1], "rating") == 0) {
        book->rating = parsed.number;
    } else {
        book->tag_count = parsed.tag_count;
        for (index = 0; index < parsed.tag_count; index += 1) {
            safe_copy(book->tags[index], MAX_TAG_LEN + 1, parsed.tags[index]);
        }
    }
    history_record_update(hist, fields.items[0], &old_book);
    field_text(book, fields.items[1], new_text, sizeof(new_text));
    result.ok = 1;
    snprintf(result.message, sizeof(result.message), "OK UPDATE %s|%s|%s|%s",
             fields.items[0], fields.items[1], old_text, new_text);
    return result;
}

MutationResult delete_book(Store *lib, History *hist, const char *rest) {
    MutationResult result;
    char book_id[MAX_FIELD_LEN];
    Book removed;
    result.ok = 0;
    result.message[0] = '\0';
    if (rest[0] == '\0') {
        safe_copy(result.message, sizeof(result.message), ERR_ARG_COUNT);
        return result;
    }
    safe_copy(book_id, sizeof(book_id), rest);
    trim_inplace(book_id);
    if (strchr(book_id, '|') != NULL) {
        safe_copy(result.message, sizeof(result.message), ERR_ARG_COUNT);
        return result;
    }
    if (!valid_id(book_id)) {
        safe_copy(result.message, sizeof(result.message), ERR_BAD_ID);
        return result;
    }
    if (!store_has(lib, book_id)) {
        safe_copy(result.message, sizeof(result.message), ERR_NOT_FOUND);
        return result;
    }
    removed = *store_get(lib, book_id);
    store_drop(lib, book_id);
    history_record_delete(hist, &removed);
    result.ok = 1;
    snprintf(result.message, sizeof(result.message), "OK DEL %s", book_id);
    return result;
}
