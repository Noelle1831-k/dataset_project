"""Create, update and delete state transitions with validation."""

import parser
import store


def _code_error(code):
    if code == parser.BAD_RANGE:
        return parser.ERR_BAD_RANGE
    if code == parser.BAD_TAG:
        return parser.ERR_BAD_VALUE
    return parser.ERR_BAD_VALUE


def add_book(lib, hist, rest):
    fields = parser.split_fields(rest, 7)
    if fields is None:
        return False, parser.ERR_ARG_COUNT
    book_id, title, author, year_text, pages_text, rating_text, tags_text = fields
    if not parser.valid_id(book_id):
        return False, parser.ERR_BAD_ID
    if lib.has(book_id):
        return False, parser.ERR_DUP_ID
    if lib.full():
        return False, parser.ERR_LIMIT
    if not parser.valid_text(title) or not parser.valid_text(author):
        return False, parser.ERR_BAD_VALUE
    code, year = parser.parse_int(year_text, 1000, 2100)
    if code != parser.OK:
        return False, _code_error(code)
    code, pages = parser.parse_int(pages_text, 1, 100000)
    if code != parser.OK:
        return False, _code_error(code)
    code, rating = parser.parse_int(rating_text, 0, 10000)
    if code != parser.OK:
        return False, _code_error(code)
    code, tags = parser.parse_tags(tags_text)
    if code != parser.OK:
        return False, _code_error(code)
    book = store.make_book(book_id, title.strip(), author.strip(), year, pages, rating, tags)
    if not lib.insert(book):
        return False, parser.ERR_LIMIT
    hist.record_add(book)
    return True, "OK ADD " + book_id


def update_book(lib, hist, rest):
    fields = parser.split_fields(rest, 3)
    if fields is None:
        return False, parser.ERR_ARG_COUNT
    book_id, field, value = fields
    if not parser.valid_id(book_id):
        return False, parser.ERR_BAD_ID
    if field not in ("title", "author", "year", "pages", "rating", "tags"):
        return False, parser.ERR_BAD_FIELD
    book = lib.get(book_id)
    if book is None:
        return False, parser.ERR_NOT_FOUND
    old_text = book.field_text(field)
    code, parsed = parser.parse_field(field, value)
    if code != parser.OK:
        return False, _code_error(code)
    old_snap = book.snapshot()
    if field == "title":
        book.title = parsed
    elif field == "author":
        book.author = parsed
    elif field == "year":
        book.year = parsed
    elif field == "pages":
        book.pages = parsed
    elif field == "rating":
        book.rating = parsed
    else:
        book.tags = list(parsed)
    hist.record_update(book_id, old_snap)
    new_text = book.field_text(field)
    return True, "OK UPDATE " + book_id + "|" + field + "|" + old_text + "|" + new_text


def delete_book(lib, hist, rest):
    if rest == "":
        return False, parser.ERR_ARG_COUNT
    book_id = rest.strip()
    if "|" in book_id:
        return False, parser.ERR_ARG_COUNT
    if not parser.valid_id(book_id):
        return False, parser.ERR_BAD_ID
    book = lib.get(book_id)
    if book is None:
        return False, parser.ERR_NOT_FOUND
    lib.drop(book_id)
    hist.record_delete(book)
    return True, "OK DEL " + book_id
