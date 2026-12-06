"""Undo stack: records the inverse of every successful mutation."""
from store import Article

MAX_FRAMES = 256
OP_ADD = "ADD"
OP_DEL = "DEL"
OP_UPD = "UPD"


class Frame:
    __slots__ = ("op", "snapshot")

    def __init__(self, op, snapshot):
        self.op = op
        self.snapshot = snapshot


def record(frames, op, article):
    """Push a cloned pre-image of the affected article, dropping the oldest."""
    frames.append(Frame(op, article.clone()))
    overflow = len(frames) - MAX_FRAMES
    if overflow > 0:
        del frames[0:overflow]


def undo_last(store, frames):
    """Pop one frame and replay its inverse. Returns the frame or None."""
    if not frames:
        return None
    frame = frames.pop()
    article = frame.snapshot
    if frame.op == OP_ADD:
        store.remove(article.ident)
    else:
        restored = Article(article.ident, article.category, article.sentiment,
                           article.views, article.title, article.created_at)
        restored.reactions = article.reactions
        store.insert(restored)
    return frame
