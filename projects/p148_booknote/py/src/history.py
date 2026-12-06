"""Undo log: record each state transition and replay its exact inverse."""

import parser
import store as store_module

ACT_BOOK = 0
ACT_NOTE = 1
ACT_REVISE = 2
ACT_DEL = 3


class Action:
    __slots__ = ("kind", "book", "note", "old_words", "old_tag")

    def __init__(self, kind):
        self.kind = kind
        self.book = None
        self.note = None
        self.old_words = 0
        self.old_tag = ""


def push(store, action):
    if len(store.history) >= store_module.MAX_HISTORY:
        store.history.pop(0)
    store.history.append(action)


def record_book(store, book):
    action = Action(ACT_BOOK)
    action.book = book
    push(store, action)


def record_note(store, note):
    action = Action(ACT_NOTE)
    action.note = note
    push(store, action)


def record_revise(store, note, old_words, old_tag):
    action = Action(ACT_REVISE)
    action.note = note
    action.old_words = old_words
    action.old_tag = old_tag
    push(store, action)


def record_del(store, note):
    action = Action(ACT_DEL)
    action.note = note.copy()
    push(store, action)


def apply_inverse(store, action):
    if action.kind == ACT_BOOK:
        bid = action.book.bid
        doomed = []
        for nid in list(store.note_order):
            if store.notes[nid].bid == bid:
                doomed.append(store.notes[nid])
        for note in doomed:
            store.drop_note(note.nid)
        store.drop_book(bid)
        kept = []
        for item in store.history:
            if item.book is not None and item.book.bid == bid:
                continue
            if item.note is not None and item.note.bid == bid:
                continue
            kept.append(item)
        store.history = kept
    elif action.kind == ACT_NOTE:
        store.drop_note(action.note.nid)
    elif action.kind == ACT_REVISE:
        live = store.get_note(action.note.nid)
        if live is not None:
            live.words = action.old_words
            live.tag = action.old_tag
    elif action.kind == ACT_DEL:
        if store.get_note(action.note.nid) is None and store.note_count() < store_module.MAX_NOTES:
            store.add_note(action.note.copy())


def undo(store, k):
    target = min(k, len(store.history))
    steps = 0
    while steps < target and len(store.history) > 0:
        action = store.history.pop()
        apply_inverse(store, action)
        steps += 1
    return steps


def depth(store):
    return len(store.history)
