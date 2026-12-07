"""Stateful command operations, policy guards, and output composition."""
from domain import Photo, luminance, valid_mode
from lexer import (LexError, arg_int, parse_hex, valid_id, valid_name)
from journal import JournalLog
from metrics import (render_filter, render_inspect,
                     render_leaderboard, render_palette)
from registry import Repository
import search

MAX_TOP = 32
MAX_STEPS = 64


class OperationEngine:
    """Coordinates repository, journal, search, and metric rendering."""

    def __init__(self):
        self.registry = Repository()
        self.journal = JournalLog()

    def _identity(self, args):
        photo_id = args.get("id", "")
        if not valid_id(photo_id):
            raise LexError("BAD_ARG")
        return photo_id

    def load(self, args):
        """Create or reset a photo while preserving its previous state."""
        photo_id = self._identity(args)
        name = args.get("name", "")
        if not valid_name(name):
            raise LexError("BAD_ARG")
        before = self.registry.get(photo_id)
        if before is None and self.registry.size() >= 128:
            raise LexError("LIMIT")
        self.journal.record(photo_id, before.clone() if before else None)
        fresh = Photo(photo_id, name)
        self.registry.put(fresh)
        return ["OK LOAD id=%s name=%s" % (photo_id, name)]

    def pixel(self, args):
        """Accumulate a validated color sample in an existing photo."""
        photo_id = self._identity(args)
        photo = self.registry.require(photo_id)
        code = parse_hex(args.get("hex", ""))
        amount = arg_int(args, "count", 1, 100000, 1)
        if code not in photo.colors and len(photo.colors) >= 128:
            raise LexError("LIMIT")
        if photo.total + amount > 1000000000:
            raise LexError("LIMIT")
        self.journal.record(photo_id, photo.clone())
        photo.add_samples(code, amount)
        alert = "capacity" if len(photo.colors) >= 128 else "none"
        return ["OK PIXEL id=%s hex=#%s added=%d total=%d colors=%d alert=%s"
                % (photo_id, code, amount, photo.total, len(photo.colors), alert)]

    def generate(self, args):
        """Build a ranked dominant or complementary palette."""
        photo = self.registry.require(self._identity(args))
        top = arg_int(args, "top", 1, MAX_TOP, 5)
        mode = args.get("mode", "dominant").lower()
        if not valid_mode(mode):
            raise LexError("BAD_ARG")
        if not photo.colors:
            raise LexError("EMPTY")
        return render_palette(photo, search.top_colors(photo, top), mode)

    def filter(self, args):
        """Filter by luminance and emit a stably sorted color slice."""
        photo = self.registry.require(self._identity(args))
        low = arg_int(args, "min_lum", 0, 255, 0)
        high = arg_int(args, "max_lum", 0, 255, 255)
        if low > high:
            raise LexError("BAD_ARG")
        order = args.get("sort", "hex").lower()
        if order not in ("count", "lum", "hue", "hex"):
            raise LexError("BAD_ARG")
        top = arg_int(args, "top", 1, 64, 10)
        matched, rows = search.filter_colors(photo, low, high, order, top)
        return render_filter(photo, matched, rows, order)

    def inspect(self, args):
        """Report aggregate and dominant-color statistics for one photo."""
        photo = self.registry.require(self._identity(args))
        return render_inspect(photo)

    def rollback(self, args):
        """Replay photo-local history and report the restored depth."""
        photo_id = self._identity(args)
        steps = arg_int(args, "steps", 1, MAX_STEPS, 1)
        if self.journal.pending(photo_id) == 0:
            raise LexError("EMPTY")
        applied, remaining = self.journal.rollback(photo_id, steps, self.registry)
        active = "yes" if self.registry.has(photo_id) else "no"
        return ["OK ROLLBACK id=%s applied=%d remaining=%d active=%s"
                % (photo_id, applied, remaining, active)]

    def leaderboard(self, args):
        """Rank active photos by palette breadth and sample volume."""
        top = arg_int(args, "top", 1, 64, 5)
        rows = search.leaderboard(self.registry, top)
        return render_leaderboard(rows)

    def dispatch(self, command):
        """Route a parsed command to a stateful operation."""
        handlers = {
            "LOAD": self.load,
            "PIXEL": self.pixel,
            "GENERATE": self.generate,
            "FILTER": self.filter,
            "INSPECT": self.inspect,
            "ROLLBACK": self.rollback,
            "LEADERBOARD": self.leaderboard,
        }
        handler = handlers.get(command["verb"])
        if handler is None:
            raise LexError("SYNTAX")
        return handler(command["args"])
