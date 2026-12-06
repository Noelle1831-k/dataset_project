#include "app.hpp"

using namespace std;

static bool is_updatable(const string& field) {
    return field == "title" || field == "author" || field == "year" ||
           field == "pages" || field == "rating" || field == "tags";
}

static string field_text(const Book& book, const string& field) {
    if (field == "title") {
        return book.title;
    }
    if (field == "author") {
        return book.author;
    }
    if (field == "year") {
        return to_string(book.year);
    }
    if (field == "pages") {
        return to_string(book.pages);
    }
    if (field == "rating") {
        return to_string(book.rating);
    }
    if (field == "tags") {
        return tag_str(book);
    }
    return "-";
}

MutationResult add_book(Store& lib, History& hist, const string& rest) {
    MutationResult result;
    result.ok = false;
    vector<string> fields;
    if (!split_fields(rest, 7, fields)) {
        result.message = ERR_ARG_COUNT;
        return result;
    }
    string book_id = fields[0];
    if (!valid_id(book_id)) {
        result.message = ERR_BAD_ID;
        return result;
    }
    if (store_has(lib, book_id)) {
        result.message = ERR_DUP_ID;
        return result;
    }
    if (store_full(lib)) {
        result.message = ERR_LIMIT;
        return result;
    }
    if (!valid_text(fields[1]) || !valid_text(fields[2])) {
        result.message = ERR_BAD_VALUE;
        return result;
    }
    ParsedInt year = parse_int(fields[3], 1000, 2100);
    if (year.code != OK) {
        result.message = code_error(year.code);
        return result;
    }
    ParsedInt pages = parse_int(fields[4], 1, 100000);
    if (pages.code != OK) {
        result.message = code_error(pages.code);
        return result;
    }
    ParsedInt rating = parse_int(fields[5], 0, 10000);
    if (rating.code != OK) {
        result.message = code_error(rating.code);
        return result;
    }
    vector<string> tags;
    if (!parse_tags(fields[6], tags)) {
        result.message = code_error(BAD_TAG);
        return result;
    }
    Book book;
    book.id = book_id;
    book.title = trim(fields[1]);
    book.author = trim(fields[2]);
    book.year = year.value;
    book.pages = pages.value;
    book.rating = rating.value;
    book.tags = tags;
    if (!store_insert(lib, book)) {
        result.message = ERR_LIMIT;
        return result;
    }
    history_record_add(hist, book);
    result.ok = true;
    result.message = "OK ADD " + book_id;
    return result;
}

MutationResult update_book(Store& lib, History& hist, const string& rest) {
    MutationResult result;
    result.ok = false;
    vector<string> fields;
    if (!split_fields(rest, 3, fields)) {
        result.message = ERR_ARG_COUNT;
        return result;
    }
    string book_id = fields[0];
    string field = fields[1];
    if (!valid_id(book_id)) {
        result.message = ERR_BAD_ID;
        return result;
    }
    if (!is_updatable(field)) {
        result.message = ERR_BAD_FIELD;
        return result;
    }
    Book* book = store_get(lib, book_id);
    if (book == NULL) {
        result.message = ERR_NOT_FOUND;
        return result;
    }
    string old_text = field_text(*book, field);
    FieldValue parsed = parse_field(field, fields[2]);
    if (parsed.code != OK) {
        result.message = code_error(parsed.code);
        return result;
    }
    Book old_book = *book;
    if (field == "title") {
        book->title = parsed.text;
    } else if (field == "author") {
        book->author = parsed.text;
    } else if (field == "year") {
        book->year = parsed.number;
    } else if (field == "pages") {
        book->pages = parsed.number;
    } else if (field == "rating") {
        book->rating = parsed.number;
    } else {
        book->tags = parsed.tags;
    }
    history_record_update(hist, book_id, old_book);
    result.ok = true;
    result.message = "OK UPDATE " + book_id + "|" + field + "|" +
                     old_text + "|" + field_text(*book, field);
    return result;
}

MutationResult delete_book(Store& lib, History& hist, const string& rest) {
    MutationResult result;
    result.ok = false;
    if (rest.empty()) {
        result.message = ERR_ARG_COUNT;
        return result;
    }
    string book_id = trim(rest);
    if (book_id.find('|') != string::npos) {
        result.message = ERR_ARG_COUNT;
        return result;
    }
    if (!valid_id(book_id)) {
        result.message = ERR_BAD_ID;
        return result;
    }
    Book* book = store_get(lib, book_id);
    if (book == NULL) {
        result.message = ERR_NOT_FOUND;
        return result;
    }
    Book removed = *book;
    store_drop(lib, book_id);
    history_record_delete(hist, removed);
    result.ok = true;
    result.message = "OK DEL " + book_id;
    return result;
}
