"""Table-driven command router and stdin -> stdout event loop."""

from __future__ import annotations

import sys

from lexer import LexError, parse_id, parse_int, require_keys, split_line
from metrics import compute_stats, format_rank_row, format_stats
from ops import OperationEngine
from search import rank_pilots

METRICS = ("score", "kills", "hull")


class Application:
    """Thin routing layer over one operation engine and journal."""

    def __init__(self) -> None:
        self.engine = OperationEngine()

    def _ready(self) -> None:
        if not self.engine.registry.initialized:
            raise LexError("NOT_READY")

    def inspect(self, fields: dict) -> list[str]:
        """Render one exact pilot or sector record."""
        self._ready()
        if set(fields) == {"pilot"}:
            ident = parse_id(fields["pilot"])
            pilot = self.engine.registry.pilot(ident)
            if pilot is None:
                raise LexError("NOT_FOUND")
            return [
                f"PILOT id={ident} ship={pilot.ship} hull={pilot.hull} "
                f"max_hull={pilot.max_hull} status={pilot.status} "
                f"kills={pilot.kills} score={pilot.score} shots={pilot.shots}"
            ]
        if set(fields) == {"sector"}:
            ident = parse_id(fields["sector"])
            sector = self.engine.registry.sector(ident)
            if sector is None:
                raise LexError("NOT_FOUND")
            return [
                f"SECTOR id={ident} threat={sector.threat} "
                f"integrity={sector.integrity} max_integrity={sector.max_integrity} "
                f"reward={sector.reward} status={sector.status} "
                f"visits={sector.visits} damage={sector.damage}"
            ]
        raise LexError("BAD_ARG")

    def rank(self, fields: dict) -> list[str]:
        """Validate a leaderboard request and append campaign statistics."""
        self._ready()
        require_keys(fields, {"metric", "limit"})
        metric = fields["metric"].lower()
        if metric not in METRICS:
            raise LexError("BAD_ARG")
        limit = parse_int(fields["limit"], 1, 10)
        reg = self.engine.registry
        ranked = rank_pilots(list(reg.pilots.values()), metric, limit)
        lines = [f"RANK metric={metric} count={len(ranked)}"]
        for place, pilot in enumerate(ranked, 1):
            lines.append(format_rank_row(place, pilot, metric))
        stats = compute_stats(
            list(reg.pilots.values()), list(reg.sectors.values()),
            self.engine.journal.depth(),
        )
        lines.append(format_stats(stats))
        return lines

    def rollback(self, fields: dict) -> list[str]:
        """Route bounded replay through the journal."""
        self._ready()
        require_keys(fields, {"steps"})
        steps = parse_int(fields["steps"], 1, 12)
        restored = self.engine.journal.rollback(self.engine.registry, steps)
        return [f"OK ROLLBACK steps={steps} depth={self.engine.journal.depth()} restored={restored}"]

    def handle(self, line: str):
        """Return (output lines, should_stop) for one input line."""
        parsed = split_line(line)
        if parsed is None:
            return [], False
        command, fields = parsed
        if command in ("EXIT", "QUIT"):
            if fields:
                raise LexError("BAD_ARG")
            return ["OK BYE"], True
        handlers = {
            "INIT": self.engine.initialize,
            "REGISTER": self.engine.register,
            "SCAN": self.engine.scan,
            "ENGAGE": self.engine.engage,
            "ROLLBACK": self.rollback,
            "INSPECT": self.inspect,
            "RANK": self.rank,
        }
        handler = handlers.get(command)
        if handler is None:
            raise LexError("UNKNOWN_CMD")
        return handler(fields), False


def main() -> int:
    """Process every stdin line; protocol errors never terminate the session."""
    app = Application()
    for raw in sys.stdin:
        try:
            lines, stop = app.handle(raw)
            for line in lines:
                print(line)
            if stop:
                return 0
        except LexError as error:
            print(f"ERR {error.code}")
        except Exception:
            print("ERR INTERNAL")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
