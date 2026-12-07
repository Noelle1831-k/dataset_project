"""Canvas and frame containers with id indexing."""


class Frame:
    def __init__(self, fid, style, x, y, w, h, border, effect):
        self.id = fid
        self.style = style
        self.x = x
        self.y = y
        self.w = w
        self.h = h
        self.border = border
        self.effect = effect

    def area(self):
        return self.w * self.h

    def snapshot(self):
        return (self.style, self.x, self.y, self.w, self.h, self.border, self.effect)

    def restore(self, state):
        self.style = state[0]
        self.x = state[1]
        self.y = state[2]
        self.w = state[3]
        self.h = state[4]
        self.border = state[5]
        self.effect = state[6]

    def render(self):
        return "%d %s %d %d %d %d %d %s" % (
            self.id, self.style, self.x, self.y, self.w, self.h, self.border, self.effect
        )


class Store:
    def __init__(self):
        self.reset_canvas(0, 0, "")

    def reset_canvas(self, width, height, bg):
        self.canvas_w = width
        self.canvas_h = height
        self.bg = bg
        self.has_canvas = width > 0 and height > 0
        self.frames = []
        self.next_id = 1
        self.history = []

    def clear_frames(self):
        self.frames = []
        self.next_id = 1
        self.history = []

    def count(self):
        return len(self.frames)

    def index_of(self, fid):
        i = 0
        while i < len(self.frames):
            if self.frames[i].id == fid:
                return i
            i += 1
        return -1

    def find(self, fid):
        idx = self.index_of(fid)
        if idx < 0:
            return None
        return self.frames[idx]

    def capacity(self):
        return self.canvas_w * self.canvas_h

    def fits(self, x, y, w, h):
        if x < 0 or y < 0:
            return False
        if x + w > self.canvas_w:
            return False
        if y + h > self.canvas_h:
            return False
        return True

    def insert(self, style, x, y, w, h, border, effect):
        frame = Frame(self.next_id, style, x, y, w, h, border, effect)
        self.next_id += 1
        self.frames.append(frame)
        return frame

    def remove_at(self, idx):
        frame = self.frames.pop(idx)
        return frame
