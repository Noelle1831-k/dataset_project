"""Clip containers, order indexing and derived stitch arithmetic."""

from parser import parse_uint


class Store:
    def __init__(self):
        self.clips = {}
        self.order = []
        self.version = 0

    def size(self):
        return len(self.order)

    def has(self, cid):
        return cid in self.clips

    def get(self, cid):
        return self.clips.get(cid)

    def index_of(self, cid):
        for i in range(len(self.order)):
            if self.order[i] == cid:
                return i
        return -1

    def add(self, clip):
        if clip["id"] in self.clips:
            return -1
        self.clips[clip["id"]] = clip
        self.order.append(clip["id"])
        self.version += 1
        return len(self.order) - 1

    def remove(self, cid):
        pos = self.index_of(cid)
        if pos < 0:
            return -1
        del self.clips[cid]
        self.order.pop(pos)
        self.version += 1
        return pos

    def move(self, cid, pos):
        cur = self.index_of(cid)
        if cur < 0 or pos < 0 or pos >= len(self.order):
            return -1
        if cur != pos:
            token = self.order.pop(cur)
            self.order.insert(pos, token)
            self.version += 1
        return pos

    def ordered(self):
        out = []
        for cid in self.order:
            clip = self.clips.get(cid)
            if clip is not None:
                out.append(clip)
        return out

    def snapshot(self):
        copies = {}
        for cid, clip in self.clips.items():
            copies[cid] = dict(clip)
        return (copies, list(self.order), self.version)

    def restore(self, snap):
        copies, order, version = snap
        self.clips = copies
        self.order = order
        self.version = version


def base_of(clip):
    return clip["dur"] // (clip["tier"] + 1)


def overlap_of(left, right):
    if left is None or right is None:
        return 0
    small = min(base_of(left), base_of(right))
    return (small * (1 + right["trans"])) // 4


def cost_at(store, pos):
    clips = store.ordered()
    if pos < 0 or pos >= len(clips):
        return 0
    cur = clips[pos]
    base = base_of(cur)
    if pos + 1 < len(clips):
        return base + overlap_of(cur, clips[pos + 1])
    return base


def total_overlap(store):
    clips = store.ordered()
    total = 0
    for i in range(len(clips) - 1):
        total += overlap_of(clips[i], clips[i + 1])
    return total


def make_clip(cid, src, dur, tier, trans):
    return {"id": cid, "src": src, "dur": dur, "tier": tier, "trans": trans}
