"""Entity containers, capacity limits and derived frame geometry."""

MAX_IMAGES = 256
MAX_FRAMES = 64
MAX_PLACEMENTS = 256
UNDO_DEPTH = 64
MAX_ID = 1000000


class Image:
    __slots__ = ("w", "h")

    def __init__(self, w, h):
        self.w = w
        self.h = h


class Frame:
    __slots__ = ("border",)

    def __init__(self, border):
        self.border = border


class Placement:
    __slots__ = ("pid", "iid", "fid", "x", "y", "w", "h")

    def __init__(self, pid, iid, fid, x, y, w, h):
        self.pid = pid
        self.iid = iid
        self.fid = fid
        self.x = x
        self.y = y
        self.w = w
        self.h = h


class State:
    def __init__(self):
        self.canvas_w = 0
        self.canvas_h = 0
        self.images = {}
        self.frames = {}
        self.places = {}

    def has_canvas(self):
        return self.canvas_w > 0 and self.canvas_h > 0

    def area(self):
        return self.canvas_w * self.canvas_h

    def clone(self):
        copy = State()
        copy.canvas_w = self.canvas_w
        copy.canvas_h = self.canvas_h
        copy.images = {k: Image(v.w, v.h) for k, v in self.images.items()}
        copy.frames = {k: Frame(v.border) for k, v in self.frames.items()}
        places = {}
        for key, p in self.places.items():
            places[key] = Placement(p.pid, p.iid, p.fid, p.x, p.y, p.w, p.h)
        copy.places = places
        return copy

    def restore(self, snap):
        self.canvas_w = snap.canvas_w
        self.canvas_h = snap.canvas_h
        self.images = snap.images
        self.frames = snap.frames
        self.places = snap.places
        snap.images = {}
        snap.frames = {}
        snap.places = {}


def area_of(place):
    return place.w * place.h


def matte_of(place, border):
    inner_w = place.w - 2 * border
    inner_h = place.h - 2 * border
    if inner_w < 0:
        inner_w = 0
    if inner_h < 0:
        inner_h = 0
    return place.w * place.h - inner_w * inner_h


def border_of(state, fid):
    frame = state.frames.get(fid)
    if frame is None:
        return 0
    return frame.border
