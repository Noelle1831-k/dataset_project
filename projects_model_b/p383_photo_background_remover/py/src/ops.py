"""Stateful mutation engine: load, paint, mask, apply and rollback."""

from lexer import parse_id, parse_int, parse_range
from domain import (
    MAX_DIM,
    TRANSPARENT,
    ERR_SYNTAX,
    ERR_BAD_ARG,
    ERR_DUP_ID,
    ERR_NO_PHOTO,
    ERR_NO_HISTORY,
    ERR_BAD_MODE,
    make_photo,
    mode_of,
    valid_color,
)
from journal import JournalLog
from metrics import subject_count

EMPTY_SUBJECT_ALERT = "ALERT EMPTY_SUBJECT %s"


class OperationEngine:
    """Applies validated mutations and journals every accepted state."""

    def __init__(self, registry):
        self.registry = registry
        self.journals = {}

    def _log(self, pid):
        if pid not in self.journals:
            self.journals[pid] = JournalLog()
        return self.journals[pid]

    def _commit(self, photo):
        photo.version += 1
        self._log(photo.pid).push(photo)

    def load(self, toks):
        """Create a background-filled raster."""
        if len(toks) != 5:
            return [ERR_SYNTAX]
        pid = parse_id(toks[1])
        w = parse_range(toks[2], 1, MAX_DIM)
        h = parse_range(toks[3], 1, MAX_DIM)
        bg = parse_range(toks[4], 0, 255)
        if pid is None or w is None or h is None or bg is None:
            return [ERR_BAD_ARG]
        if self.registry.find(pid) is not None:
            return [ERR_DUP_ID]
        photo = make_photo(pid, w, h, bg)
        self.registry.add(photo)
        self._log(pid).push(photo)
        return ["OK LOAD %s w=%d h=%d pixels=%d bg=%d" % (pid, w, h, w * h, bg)]

    def paint(self, toks):
        """Overwrite one pixel color."""
        if len(toks) != 5:
            return [ERR_SYNTAX]
        pid = parse_id(toks[1])
        photo = self.registry.find(pid)
        if photo is None:
            return [ERR_BAD_ARG if pid is None else ERR_NO_PHOTO]
        x = parse_int(toks[2])
        y = parse_int(toks[3])
        color = parse_int(toks[4])
        if x is None or y is None or color is None:
            return [ERR_BAD_ARG]
        if not photo.inside(x, y) or not valid_color(color):
            return [ERR_BAD_ARG]
        photo.colors[photo.index(x, y)] = color
        self._commit(photo)
        return ["OK PAINT %s x=%d y=%d c=%d version=%d" % (pid, x, y, color, photo.version)]

    def mask(self, toks):
        """Flip one pixel between subject and background."""
        if len(toks) != 5:
            return [ERR_SYNTAX]
        pid = parse_id(toks[1])
        photo = self.registry.find(pid)
        if photo is None:
            return [ERR_BAD_ARG if pid is None else ERR_NO_PHOTO]
        x = parse_int(toks[2])
        y = parse_int(toks[3])
        value = parse_int(toks[4])
        if x is None or y is None or value is None:
            return [ERR_BAD_ARG]
        if not photo.inside(x, y) or value not in (0, 1):
            return [ERR_BAD_ARG]
        photo.masks[photo.index(x, y)] = value
        self._commit(photo)
        return ["OK MASK %s x=%d y=%d v=%d subject=%d version=%d"
                % (pid, x, y, value, subject_count(photo), photo.version)]

    def apply(self, toks):
        """Run CUTOUT, REFINE or REPLACE against the current raster."""
        if len(toks) < 3 or len(toks) > 4:
            return [ERR_SYNTAX]
        pid = parse_id(toks[1])
        photo = self.registry.find(pid)
        if photo is None:
            return [ERR_BAD_ARG if pid is None else ERR_NO_PHOTO]
        mode = mode_of(toks[2])
        if mode is None:
            return [ERR_BAD_MODE]
        arg = toks[3] if len(toks) == 4 else None
        if mode == "CUTOUT":
            if arg is not None:
                return [ERR_BAD_ARG]
            changed = self._cutout(photo)
        elif mode == "REFINE":
            radius = parse_range(arg, 1, 8) if arg is not None else None
            if radius is None:
                return [ERR_BAD_ARG]
            changed = self._refine(photo, radius)
        else:
            color = parse_range(arg, 0, 255) if arg is not None else None
            if color is None:
                return [ERR_BAD_ARG]
            changed = self._replace(photo, color)
        self._commit(photo)
        lines = ["OK APPLY %s mode=%s changed=%d version=%d"
                 % (pid, mode, changed, photo.version)]
        if subject_count(photo) == 0:
            lines.append(EMPTY_SUBJECT_ALERT % pid)
        return lines

    def _cutout(self, photo):
        changed = 0
        for i in range(len(photo.colors)):
            if photo.masks[i] == 0 and photo.colors[i] != TRANSPARENT:
                photo.colors[i] = TRANSPARENT
                changed += 1
        return changed

    def _replace(self, photo, color):
        changed = 0
        for i in range(len(photo.colors)):
            if photo.masks[i] == 0 and photo.colors[i] != color:
                photo.colors[i] = color
                changed += 1
        return changed

    def _refine(self, photo, radius):
        old = list(photo.masks)
        changed = 0
        for y in range(photo.h):
            for x in range(photo.w):
                if old[y * photo.w + x] != 1:
                    continue
                fringe = False
                for dy in range(-radius, radius + 1):
                    for dx in range(-radius, radius + 1):
                        nx, ny = x + dx, y + dy
                        if photo.inside(nx, ny) and old[ny * photo.w + nx] == 0:
                            fringe = True
                            break
                    if fringe:
                        break
                if fringe:
                    photo.masks[y * photo.w + x] = 0
                    changed += 1
        return changed

    def rollback(self, toks):
        """Replay a journalled state."""
        if len(toks) != 3:
            return [ERR_SYNTAX]
        pid = parse_id(toks[1])
        photo = self.registry.find(pid)
        if photo is None:
            return [ERR_BAD_ARG if pid is None else ERR_NO_PHOTO]
        steps = parse_int(toks[2])
        if steps is None or steps < 1:
            return [ERR_BAD_ARG]
        if not self._log(pid).rollback(photo, steps):
            return [ERR_NO_HISTORY]
        return ["OK ROLLBACK %s steps=%d version=%d subject=%d"
                % (pid, steps, photo.version, subject_count(photo))]
