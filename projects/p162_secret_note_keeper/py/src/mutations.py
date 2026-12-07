"""State transitions for notebooks and notes, with journal side effects."""

import history
import parser
import ranking
import store


def _ok_book(vault, bid):
    return "OK BOOK %s %d" % (bid, len(vault.books))


def op_book(vault, tokens):
    """BOOK <bid> <name> creates a notebook."""
    if len(tokens) != 3:
        return "ERR ARG"
    bid = tokens[1]
    name = tokens[2]
    if not parser.valid_id(bid) or not parser.valid_text(name):
        return "ERR ARG"
    if bid in vault.books:
        return "ERR DUP_BOOK"
    vault.add_book(bid, name)
    history.record(vault, history.KIND_BOOK, bid=bid)
    return _ok_book(vault, bid)


def op_add(vault, tokens):
    """ADD <nid> <bid> <prio> <plain> stores an encrypted note."""
    if len(tokens) != 5:
        return "ERR ARG"
    nid = tokens[1]
    bid = tokens[2]
    prio = parser.parse_prio(tokens[3])
    body = tokens[4]
    if not parser.valid_id(nid) or not parser.valid_id(bid):
        return "ERR ARG"
    if prio is None:
        return "ERR RANGE"
    if not parser.valid_text(body):
        return "ERR ARG"
    if bid not in vault.books:
        return "ERR NO_BOOK"
    if nid in vault.notes:
        return "ERR DUP_NOTE"
    note = vault.add_note(nid, bid, prio, body)
    history.record(vault, history.KIND_ADD, nid=nid, bid=bid)
    return "OK ADD %s %s %d" % (nid, bid, ranking.note_score(vault, note))


def op_edit(vault, tokens):
    """EDIT <nid> <prio> <plain> rewrites the payload and bumps the revision."""
    if len(tokens) != 4:
        return "ERR ARG"
    nid = tokens[1]
    prio = parser.parse_prio(tokens[2])
    body = tokens[3]
    if not parser.valid_id(nid):
        return "ERR ARG"
    if prio is None:
        return "ERR RANGE"
    if not parser.valid_text(body):
        return "ERR ARG"
    note = vault.notes.get(nid)
    if note is None or note.deleted:
        return "ERR NO_NOTE"
    history.record(
        vault,
        history.KIND_EDIT,
        nid=nid,
        bid=note.book,
        old_prio=note.prio,
        old_rev=note.rev,
        old_body=note.body,
    )
    note.prio = prio
    note.rev += 1
    note.body = store.scramble(body, note.book, nid)
    return "OK EDIT %s %d %d" % (nid, note.rev, ranking.note_score(vault, note))


def op_del(vault, tokens):
    """DEL <nid> tombstones a note while keeping its identifier reserved."""
    if len(tokens) != 2:
        return "ERR ARG"
    nid = tokens[1]
    if not parser.valid_id(nid):
        return "ERR ARG"
    note = vault.notes.get(nid)
    if note is None or note.deleted:
        return "ERR NO_NOTE"
    history.record(vault, history.KIND_DEL, nid=nid, bid=note.book)
    note.deleted = True
    return "OK DEL %s %d" % (nid, vault.active_count())
