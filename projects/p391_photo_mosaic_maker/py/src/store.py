"""Core mosaic entities, canvas storage and lookup indexes."""

MAX_SIDE = 96


class Tile:
    """A symbolic source image available for stamping onto the canvas."""

    __slots__ = ("tid", "color", "width", "height", "focus")

    def __init__(self, tid, color, width, height, focus):
        self.tid = tid
        self.color = color
        self.width = width
        self.height = height
        self.focus = focus


class Canvas:
    """A rectangular pixel grid plus its tile registry."""

    def __init__(self, width, height, style=0):
        self.width = width
        self.height = height
        self.style = style
        self.colors = [[0 for _ in range(width)] for _ in range(height)]
        self.owners = [[0 for _ in range(width)] for _ in range(height)]
        self.tiles = []
        self.tile_index = {}
        self.history = []


class Engine:
    """Session container; a command may establish a fresh canvas."""

    __slots__ = ("canvas",)

    def __init__(self):
        self.canvas = None

    def reset(self, width, height, style):
        self.canvas = Canvas(width, height, style)
        return self.canvas

    def has_canvas(self):
        return self.canvas is not None

    def tile_count(self):
        if self.canvas is None:
            return 0
        return len(self.canvas.tiles)
