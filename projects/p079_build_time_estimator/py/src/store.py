"""In-memory project records and field access."""

FIELD_NAMES = ("modules", "loc", "complexity", "team")


class Item:
    """One project's immutable identifier plus mutable integer parameters."""

    __slots__ = ("id", "modules", "loc", "complexity", "team")

    def __init__(self, ident, modules, loc, complexity, team):
        self.id = ident
        self.modules = modules
        self.loc = loc
        self.complexity = complexity
        self.team = team

    def snapshot(self):
        return (self.id, self.modules, self.loc, self.complexity, self.team)


def init_store():
    """Create the only state container used by the engine."""
    return {"items": {}, "order": 0}


def find_item(store, ident):
    """Look up a project by identifier without raising."""
    return store["items"].get(ident)


def add_item(store, ident, modules, loc, complexity, team):
    """Insert a validated record and return it, or None on duplicate."""
    if ident in store["items"]:
        return None
    item = Item(ident, modules, loc, complexity, team)
    store["items"][ident] = item
    store["order"] += 1
    return item


def restore_item(store, snapshot):
    """Reinsert a removed record exactly as it was captured."""
    ident, modules, loc, complexity, team = snapshot
    if ident in store["items"]:
        return None
    item = Item(ident, modules, loc, complexity, team)
    store["items"][ident] = item
    store["order"] += 1
    return item


def remove_item(store, ident):
    """Remove a record and return its detached item, or None."""
    if ident not in store["items"]:
        return None
    return store["items"].pop(ident)


def field_value(item, index):
    """Read a field by the protocol's stable numeric index."""
    if index == 0:
        return item.modules
    if index == 1:
        return item.loc
    if index == 2:
        return item.complexity
    if index == 3:
        return item.team
    return -1


def set_field(item, index, value):
    """Write a field by index; callers provide validated values."""
    if index == 0:
        item.modules = value
    elif index == 1:
        item.loc = value
    elif index == 2:
        item.complexity = value
    elif index == 3:
        item.team = value


def items(store):
    """Return a stable view of live records for scans and statistics."""
    return list(store["items"].values())


def count_items(store):
    return len(store["items"])
