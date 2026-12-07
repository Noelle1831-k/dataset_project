"""Transaction journal with detached state frames and replay."""
from copy import deepcopy


class JournalLog:
    """Stack of successful mutation frames; the base frame is INIT."""

    def __init__(self):
        self.frames = []

    def reset(self, frame):
        """Start a fresh history with one baseline frame."""
        self.frames = [deepcopy(frame)]

    def capture(self, frame):
        """Append a detached post-mutation frame."""
        self.frames.append(deepcopy(frame))

    def depth(self):
        """Number of available history frames."""
        return len(self.frames)

    def rollback(self, steps):
        """Pop steps and return the restored frame, or None if empty."""
        if steps < 1:
            return None
        if steps >= len(self.frames):
            return None
        del self.frames[-steps:]
        return deepcopy(self.frames[-1])
