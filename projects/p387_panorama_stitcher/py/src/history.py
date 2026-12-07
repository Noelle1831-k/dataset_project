"""Undo journal: grouped inverse operations replayed in reverse order."""

KIND_ADD = 1
KIND_MOVE = 2
KIND_LUM = 3

MARK_LIMIT = 1024


class History:
    def __init__(self, mark_limit=MARK_LIMIT):
        self.entries = []
        self.marks = []
        self.mark_limit = mark_limit

    def begin(self):
        self.marks.append(len(self.entries))
        if len(self.marks) > self.mark_limit:
            cut = self.marks[1]
            del self.entries[0:cut]
            self.marks = [mark - cut for mark in self.marks[1:]]

    def record_add(self, fid):
        self.entries.append((KIND_ADD, fid, 0, 0, 0))

    def record_move(self, fid, old_x, old_y):
        self.entries.append((KIND_MOVE, fid, old_x, old_y, 0))

    def record_lum(self, fid, old_lum):
        self.entries.append((KIND_LUM, fid, 0, 0, old_lum))

    def depth(self):
        return len(self.marks)

    def undo(self, store):
        if not self.marks:
            return None
        cut = self.marks.pop()
        replayed = 0
        while len(self.entries) > cut:
            entry = self.entries.pop()
            replayed += 1
            kind = entry[0]
            fid = entry[1]
            if kind == KIND_ADD:
                store.erase(fid)
                continue
            frame = store.find(fid)
            if frame is None:
                continue
            if kind == KIND_MOVE:
                frame.x = entry[2]
                frame.y = entry[3]
            elif kind == KIND_LUM:
                frame.lum = entry[4]
        return replayed
