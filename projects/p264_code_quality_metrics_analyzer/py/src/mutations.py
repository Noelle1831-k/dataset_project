"""State transitions for ADD / UPDATE / DEL / UNDO with invariant checks."""
from typing import List

from analytics import calc_score
from history import History
from parser import (
    MAX_NAME_LEN, field_value, normalize_field, parse_bounded,
    parse_int, valid_ident, valid_token,
)
from store import Item, Store


class Mutator:
    def __init__(self, store: Store, history: History) -> None:
        self.store = store
        self.history = history

    def add(self, args: List[str]) -> str:
        if len(args) != 7:
            return "ERR SYNTAX"
        ident, name = args[0], args[1]
        if not valid_ident(ident) or not valid_token(name, MAX_NAME_LEN):
            return "ERR BAD_ARG"
        numbers = [parse_int(tok) for tok in args[2:]]
        if any(value is None for value in numbers):
            return "ERR BAD_ARG"
        loc, cx, dup, cov, style = numbers
        if loc < 1 or loc > 100000:
            return "ERR BAD_ARG"
        if cx < 1 or cx > 1000:
            return "ERR BAD_ARG"
        if dup < 0 or dup > 10000 or cov < 0 or cov > 10000:
            return "ERR BAD_ARG"
        if style < 0 or style > 1000:
            return "ERR BAD_ARG"
        if self.store.has(ident):
            return "ERR ID_EXISTS"
        if self.store.is_full():
            return "ERR CAPACITY"
        item = Item(ident, name, loc, cx, dup, cov, style)
        self.store.insert(item)
        self.history.record_add(ident)
        return "OK ADD %s score=%d" % (ident, calc_score(item))

    def update(self, args: List[str]) -> str:
        if len(args) != 3:
            return "ERR SYNTAX"
        ident, raw_field, raw_value = args
        if not valid_ident(ident):
            return "ERR BAD_ARG"
        field = normalize_field(raw_field)
        if field is None:
            return "ERR BAD_ARG"
        value = field_value(field, raw_value)
        if value is None:
            return "ERR BAD_ARG"
        item = self.store.get(ident)
        if item is None:
            return "ERR NO_ENTITY"
        old_value = item.value_of(field)
        item.set_field(field, value)
        self.history.record_update(ident, field, old_value)
        return "OK UPDATE %s %s=%d score=%d" % (ident, field, value, calc_score(item))

    def delete(self, args: List[str]) -> str:
        if len(args) != 1:
            return "ERR SYNTAX"
        ident = args[0]
        if not valid_ident(ident):
            return "ERR BAD_ARG"
        item = self.store.erase(ident)
        if item is None:
            return "ERR NO_ENTITY"
        self.history.record_delete(item)
        return "OK DEL %s" % ident

    def undo(self, args: List[str]) -> str:
        if len(args) != 0:
            return "ERR SYNTAX"
        played = self.history.undo(self.store)
        if played is None:
            return "ERR NO_UNDO"
        action, ident = played
        return "OK UNDO %s %s" % (action, ident)

