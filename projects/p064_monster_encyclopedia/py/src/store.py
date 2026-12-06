"""Monster record container, index maintenance and derived score."""

CAPACITY = 200


class Monster:
    """One encyclopedia entry."""

    __slots__ = ("mid", "name", "family", "tier", "hp", "atk", "def_",
                 "reward", "weakness", "defeated")

    def __init__(self, mid, name, family, tier, hp, atk, dfn, reward, weakness):
        self.mid = mid
        self.name = name
        self.family = family
        self.tier = tier
        self.hp = hp
        self.atk = atk
        self.def_ = dfn
        self.reward = reward
        self.weakness = weakness
        self.defeated = False



def new_state():
    """Fresh store: ordered record list, id index and defeat counters."""
    items = []
    index = {}
    state = {"items": items, "index": index, "total_reward": 0, "defeats": 0,
             "version": 0}
    return state


def threat_score(mon):
    """Non-negative integer threat used by ranking and analytics."""
    return mon.atk * 3 + mon.def_ * 2 + mon.tier * 10 + mon.hp // 10


def count(state):
    return len(state["items"])


def is_full(state):
    return len(state["items"]) >= CAPACITY


def find(state, mid):
    """Index lookup; returns None when the id is unknown."""
    return state["index"].get(mid)


def insert(state, mon):
    """Append a record and register it in the id index."""
    state["items"].append(mon)
    state["index"][mon.mid] = mon


def remove(state, mid):
    """Remove a record from both the list and the index."""
    mon = state["index"].pop(mid, None)
    if mon is None:
        return None
    items = state["items"]
    pos = 0
    while pos < len(items):
        if items[pos].mid == mid:
            items.pop(pos)
            break
        pos += 1
    return mon
