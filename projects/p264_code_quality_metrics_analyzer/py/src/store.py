"""Module entity container with capacity accounting and lookup helpers."""
from typing import Dict, List, Optional

CAPACITY = 256


class Item:
    __slots__ = ("ident", "name", "loc", "cx", "dup", "cov", "style")

    def __init__(self, ident: str, name: str, loc: int, cx: int, dup: int, cov: int, style: int):
        self.ident = ident
        self.name = name
        self.loc = loc
        self.cx = cx
        self.dup = dup
        self.cov = cov
        self.style = style

    def copy(self) -> "Item":
        return Item(self.ident, self.name, self.loc, self.cx, self.dup, self.cov, self.style)

    def set_field(self, field: str, value: int) -> None:
        if field == "loc":
            self.loc = value
        elif field == "cx":
            self.cx = value
        elif field == "dup":
            self.dup = value
        elif field == "cov":
            self.cov = value
        elif field == "style":
            self.style = value

    def value_of(self, field: str) -> int:
        if field == "loc":
            return self.loc
        if field == "cx":
            return self.cx
        if field == "dup":
            return self.dup
        if field == "cov":
            return self.cov
        if field == "style":
            return self.style
        return 0


class Store:
    def __init__(self) -> None:
        self._items: Dict[str, Item] = {}

    def size(self) -> int:
        return len(self._items)

    def is_full(self) -> bool:
        return len(self._items) >= CAPACITY

    def has(self, ident: str) -> bool:
        return ident in self._items

    def get(self, ident: str) -> Optional[Item]:
        return self._items.get(ident)

    def insert(self, item: Item) -> bool:
        if len(self._items) >= CAPACITY or item.ident in self._items:
            return False
        self._items[item.ident] = item
        return True

    def erase(self, ident: str) -> Optional[Item]:
        if ident not in self._items:
            return None
        return self._items.pop(ident)

    def all_items(self) -> List[Item]:
        return list(self._items.values())

    def sorted_ids(self) -> List[str]:
        return sorted(self._items.keys())
