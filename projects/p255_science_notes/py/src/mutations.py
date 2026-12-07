from parser import score_arg, text_arg, valid_key
from store import add_book, add_note, find_book, find_note, remove_note


def create_book(store, args):
    if len(args) != 2:
        return "ERR BAD_ARGS"
    book_id, subject = args
    if not valid_key(book_id) or not valid_key(subject):
        return "ERR BAD_KEY"
    if find_book(store, book_id) is not None:
        return "ERR DUP_BOOK"
    add_book(store, book_id, subject)
    return "OK BOOK " + book_id


def create_note(store, args):
    if len(args) < 5:
        return "ERR BAD_ARGS"
    note_id, book_id, tag = args[0], args[1], args[2]
    if not valid_key(note_id) or not valid_key(book_id) or not valid_key(tag):
        return "ERR BAD_KEY"
    score, error = score_arg(args[3])
    if error is not None:
        return error
    if find_book(store, book_id) is None:
        return "ERR NO_BOOK"
    if find_note(store, note_id) is not None:
        return "ERR DUP_NOTE"
    add_note(store, note_id, book_id, tag, score, text_arg(args, 4))
    return "OK ADD " + note_id


def update_note(store, args):
    if len(args) < 4:
        return "ERR BAD_ARGS"
    note = find_note(store, args[0])
    if note is None:
        return "ERR NO_NOTE"
    if not valid_key(args[2]):
        return "ERR BAD_KEY"
    score, error = score_arg(args[1])
    if error is not None:
        return error
    note["score"] = score
    note["tag"] = args[2]
    note["text"] = text_arg(args, 3)
    return "OK UPD " + note["id"]


def delete_note(store, args):
    if len(args) != 1:
        return "ERR BAD_ARGS"
    if find_note(store, args[0]) is None:
        return "ERR NO_NOTE"
    remove_note(store, args[0])
    return "OK DEL " + args[0]


def toggle_mark(store, args):
    if len(args) != 1:
        return "ERR BAD_ARGS"
    note = find_note(store, args[0])
    if note is None:
        return "ERR NO_NOTE"
    note["marked"] = 1 - note["marked"]
    return "OK MARK {0} {1}".format(note["id"], note["marked"])
