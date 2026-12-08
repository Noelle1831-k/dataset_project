"""Stateful puzzle operations: init, add, link, undo and inspect."""
from domain import (Path, Tile, ST_OK, ST_NOT_FOUND, ST_DUP, ST_FULL,
                    ST_CHAIN, ST_USED, ST_SELF, ST_STATE, ST_EMPTY, chain_ok)
from journal import Journal
from registry import Registry


class OperationEngine:
    """Command semantics layered over Registry plus Journal."""

    def __init__(self):
        self.registry = Registry(0)
        self.journal = Journal()

    def do_init(self, cap):
        """Reset the board to a fresh capacity."""
        self.registry.reset(cap)
        self.journal.clear()
        return " ".join([ST_OK, "INIT", str(cap)])

    def do_add(self, tid, num, x, y):
        """Register a numbered tile at an integer position."""
        reg = self.registry
        if tid in reg.tiles:
            return ST_DUP
        if reg.is_full():
            return ST_FULL
        self.journal.record(reg.snapshot())
        tile = Tile(tid, num, x, y)
        reg.insert(tile)
        return " ".join([ST_OK, "ADD", str(tid)])

    def do_link(self, tid, nid):
        """Append next_id to the chain ending at tile tid."""
        reg = self.registry
        if tid == nid:
            return ST_SELF
        head = reg.find(tid)
        nxt = reg.find(nid)
        if head is None or nxt is None:
            return ST_NOT_FOUND
        if nxt.path != 0:
            return ST_USED
        if head.path != 0:
            chain = reg.paths[head.path - 1]
            if chain.last().tid != tid:
                return ST_STATE
            if not chain_ok(head.num, nxt.num):
                return ST_CHAIN
            self.journal.record(reg.snapshot())
            score = chain.extend(nxt)
            nxt.path = head.path
            reg.links += 1
            return " ".join([ST_OK, "LINK", str(tid), str(chain.length()), str(score)])
        self.journal.record(reg.snapshot())
        chain = Path(tid, head)
        chain.score = chain.extend(nxt)
        reg.paths.append(chain)
        head.path = len(reg.paths)
        nxt.path = head.path
        reg.links += 1
        return " ".join([ST_OK, "LINK", str(tid), str(chain.length()), str(chain.score)])

    def do_undo(self, count):
        """Roll the board back by up to count journal frames."""
        snap = self.journal.replay(count)
        if snap is None:
            return ST_EMPTY
        self.registry.restore(snap)
        return " ".join([ST_OK, "UNDO", str(count), str(self.journal.size())])

    def do_inspect(self, tid):
        """Emit one tile plus its chain membership."""
        tile = self.registry.find(tid)
        if tile is None:
            return ST_NOT_FOUND
        chain = self.registry.path_of(tile)
        if chain is None:
            pos = 0
            length = 0
        else:
            pos = 0
            for index, member in enumerate(chain.tiles, start=1):
                if member.tid == tid:
                    pos = index
                    break
            length = chain.length()
        words = ["OK INSPECT", "id=" + str(tile.tid), "num=" + str(tile.num)]
        words.append("x=" + str(tile.x))
        words.append("y=" + str(tile.y))
        words.append("path=" + str(tile.path))
        words.append("pos=" + str(pos))
        words.append("len=" + str(length))
        return " ".join(words)
