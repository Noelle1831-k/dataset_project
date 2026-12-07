"""Rollback log: records successful state transitions and replays their inverses."""
from typing import List, Optional, Tuple

from store import Item, Store

MAX_ENTRIES = 256
EMPTY: Tuple[str, str, str, Optional[Item], int] = ("", "", "", None, 0)


class History:
    def __init__(self) -> None:
        self._entries: List[Tuple[str, str, str, Optional[Item], int]] = []

    def depth(self) -> int:
        return len(self._entries)

    def _push(self, entry: Tuple[str, str, str, Optional[Item], int]) -> None:
        self._entries.append(entry)
        if len(self._entries) > MAX_ENTRIES:
            self._entries.pop(0)

    def record_add(self, ident: str) -> None:
        self._push(("ADD", ident, "", None, 0))

    def record_update(self, ident: str, field: str, old_value: int) -> None:
        self._push(("UPDATE", ident, field, None, old_value))

    def record_delete(self, item: Item) -> None:
        self._push(("DEL", item.ident, "", item.copy(), 0))

    def undo(self, store: Store) -> Optional[Tuple[str, str]]:
        if not self._entries:
            return None
        action, ident, field, snapshot, old_value = self._entries.pop()
        if action == "ADD":
            store.erase(ident)
        elif action == "DEL":
            if snapshot is not None:
                store.insert(snapshot)
        elif action == "UPDATE":
            target = store.get(ident)
            if target is not None:
                target.set_field(field, old_value)
        return (action, ident)

    def clear(self) -> None:
        self._entries = []
