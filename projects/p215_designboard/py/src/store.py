"""Canvas state, element table and connector index."""


class Canvas(object):
    """Mutable design board state shared by every command handler."""

    def __init__(self):
        self.width = 0
        self.height = 0
        self.elements = {}
        self.order = []
        self.links = {}
        self.link_count = 0
        self.next_layer = 0

    def ready(self):
        return self.width > 0 and self.height > 0

    def reset(self, width, height):
        self.width = width
        self.height = height
        self.elements = {}
        self.order = []
        self.links = {}
        self.link_count = 0
        self.next_layer = 0

    def get(self, ident):
        return self.elements.get(ident)

    def has(self, ident):
        return ident in self.elements

    def insert(self, elem):
        self.elements[elem["id"]] = elem
        self.order.append(elem["id"])
        self.next_layer += 1

    def remove(self, ident):
        if ident not in self.elements:
            return 0
        del self.elements[ident]
        keep = []
        for key in self.order:
            if key != ident:
                keep.append(key)
        self.order = keep
        dropped = 0
        for src in list(self.links.keys()):
            targets = self.links[src]
            for dst in list(targets.keys()):
                if src == ident or dst == ident:
                    del targets[dst]
                    dropped += 1
            if len(self.links[src]) == 0:
                del self.links[src]
        self.link_count = count_link_pairs(self.links)
        return dropped

    def add_link(self, src, dst):
        targets = self.links.get(src)
        if targets is None:
            targets = {}
            self.links[src] = targets
        if dst in targets:
            return False
        targets[dst] = True
        self.link_count += 1
        return True

    def has_link(self, src, dst):
        targets = self.links.get(src)
        if targets is None:
            return False
        return dst in targets

    def out_degree(self, ident):
        targets = self.links.get(ident)
        if targets is None:
            return 0
        return len(targets)

    def in_degree(self, ident):
        total = 0
        for src in self.links:
            if ident in self.links[src]:
                total += 1
        return total

    def snapshot_elements(self):
        """Deep copy element dictionaries for the undo stack."""
        copy = {}
        for key in self.elements:
            original = self.elements[key]
            clone = {}
            for field in original:
                clone[field] = original[field]
            copy[key] = clone
        return copy

    def restore_elements(self, copy):
        self.elements = {}
        for key in copy:
            original = copy[key]
            clone = {}
            for field in original:
                clone[field] = original[field]
            self.elements[key] = clone


def build_element(ident, kind, x, y, w, h, layer):
    """Construct the canonical element record."""
    return {
        "id": ident,
        "kind": kind,
        "x": x,
        "y": y,
        "w": w,
        "h": h,
        "style": 0,
        "layer": layer,
    }


def clone_links(links):
    """Deep copy the connector adjacency map."""
    copy = {}
    for src in links:
        copy[src] = {}
        for dst in links[src]:
            copy[src][dst] = True
    return copy


def count_link_pairs(links):
    """Recount connectors from an adjacency map."""
    total = 0
    for src in links:
        total += len(links[src])
    return total
