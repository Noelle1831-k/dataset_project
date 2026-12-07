"""Operation engine for registration, runs, tuning, and history replay."""
from lexer import canonical_choice, parse_integer, valid_identifier, validate_fields
from domain import (
    CRAFT_PROFILE,
    STATUS_FINISHED,
    STATUSES,
    build_racer,
    energy_cost,
    segment_gain,
    status_for,
)
from journal import JournalLog
from metrics import render_stats, summarize
from registry import Repository
from search import filter_racers, rank_racers, render_racer


FILTER_KEYS = {"craft", "status"}
BOARD_KEYS = {"limit", "craft", "status", "stats"}
CRAFTS = tuple(CRAFT_PROFILE.keys())


class OperationEngine:
    """Apply validated commands to the repository and return output lines."""

    def __init__(self):
        self.repository = Repository()
        self.journal = JournalLog()

    def register(self, fields):
        """Create one racer from a complete four-field registration."""
        error = validate_fields(
            fields, {"id", "craft", "accel", "handling"},
            ("id", "craft", "accel", "handling"),
        )
        if error is not None:
            return [error]
        racer_id = fields["id"]
        craft = canonical_choice(fields["craft"], CRAFTS)
        accel = parse_integer(fields["accel"], 1, 20)
        handling = parse_integer(fields["handling"], 1, 20)
        if not valid_identifier(racer_id) or craft is None or accel is None or handling is None:
            return ["ERR BAD_ARG"]
        if self.repository.get(racer_id) is not None:
            return ["ERR DUPLICATE"]
        racer = build_racer(racer_id, craft, accel, handling)
        self.journal.record(self.repository.snapshot())
        self.repository.add(racer)
        return [
            f"OK REGISTER id={racer_id} craft={craft} accel={accel} handling={handling}"
        ]

    def run(self, fields):
        """Apply one deterministic race segment to an existing craft."""
        error = validate_fields(fields, {"id", "throttle", "steer"},
                                ("id", "throttle", "steer"))
        if error is not None:
            return [error]
        racer = self.repository.get(fields["id"])
        throttle = parse_integer(fields["throttle"], 1, 10)
        steer = parse_integer(fields["steer"], -5, 5)
        if racer is None:
            return ["ERR NOT_FOUND"]
        if throttle is None or steer is None:
            return ["ERR BAD_ARG"]
        if racer.status == STATUS_FINISHED:
            return ["ERR FINISHED"]
        cost = energy_cost(racer, throttle, steer)
        if cost > racer.energy:
            return ["ERR ENERGY"]
        self.journal.record(self.repository.snapshot())
        gain = segment_gain(racer, throttle, steer)
        racer.distance += gain
        racer.energy -= cost
        racer.runs += 1
        racer.best_gain = max(racer.best_gain, gain)
        racer.status = status_for(racer.distance, racer.energy)
        return [
            f"OK RUN id={racer.racer_id} gain={gain} distance={racer.distance} "
            f"energy={racer.energy} status={racer.status}"
        ]

    def tune(self, fields):
        """Adjust acceleration and handling without consuming energy."""
        error = validate_fields(fields, {"id", "accel", "handling"}, ("id",))
        if error is not None:
            return [error]
        if "accel" not in fields and "handling" not in fields:
            return ["ERR BAD_ARG"]
        racer = self.repository.get(fields["id"])
        accel = parse_integer(fields["accel"], 1, 20) if "accel" in fields else None
        handling = parse_integer(fields["handling"], 1, 20) if "handling" in fields else None
        if racer is None:
            return ["ERR NOT_FOUND"]
        if ("accel" in fields and accel is None) or ("handling" in fields and handling is None):
            return ["ERR BAD_ARG"]
        if racer.status == STATUS_FINISHED:
            return ["ERR FINISHED"]
        self.journal.record(self.repository.snapshot())
        if accel is not None:
            racer.accel = accel
        if handling is not None:
            racer.handling = handling
        return [f"OK TUNE id={racer.racer_id} accel={racer.accel} handling={racer.handling}"]

    def rollback(self, fields):
        """Restore the repository state preceding the last n mutations."""
        error = validate_fields(fields, {"n"}, ("n",))
        if error is not None:
            return [error]
        count = parse_integer(fields["n"], 1, 32)
        if count is None:
            return ["ERR BAD_ARG"]
        snapshot = self.journal.rollback(count)
        if snapshot is None:
            return ["ERR ROLLBACK"]
        self.repository.restore(snapshot)
        return [f"OK ROLLBACK n={count} remaining={self.journal.depth()} "
                f"racers={self.repository.count()}"]

    def filter(self, fields):
        """List craft or status matches in canonical id order."""
        error = validate_fields(fields, FILTER_KEYS, ())
        if error is not None:
            return [error]
        craft = canonical_choice(fields["craft"], CRAFTS) if "craft" in fields else None
        status = canonical_choice(fields["status"], STATUSES) if "status" in fields else None
        if ("craft" in fields and craft is None) or ("status" in fields and status is None):
            return ["ERR BAD_ARG"]
        found = filter_racers(self.repository.sorted_all(), craft, status)
        lines = [render_racer(racer) for racer in found]
        lines.append(f"END FILTER count={len(found)}")
        return lines

    def leaderboard(self, fields):
        """Render ranked standings and optional integer statistical rollups."""
        error = validate_fields(fields, BOARD_KEYS, ())
        if error is not None:
            return [error]
        limit = parse_integer(fields["limit"], 1, 64) if "limit" in fields else 64
        stats = parse_integer(fields["stats"], 0, 1) if "stats" in fields else 0
        craft = canonical_choice(fields["craft"], CRAFTS) if "craft" in fields else None
        status = canonical_choice(fields["status"], STATUSES) if "status" in fields else None
        if limit is None or stats is None:
            return ["ERR BAD_ARG"]
        if ("craft" in fields and craft is None) or ("status" in fields and status is None):
            return ["ERR BAD_ARG"]
        matched = filter_racers(self.repository.sorted_all(), craft, status)
        ranked = rank_racers(matched, limit)
        lines = []
        for position, racer in enumerate(ranked, 1):
            lines.append(
                f"RANK position={position} id={racer.racer_id} distance={racer.distance} "
                f"best={racer.best_gain} runs={racer.runs} status={racer.status}"
            )
        if stats == 1:
            lines.append(render_stats(summarize(matched)))
        lines.append(f"END LEADERBOARD count={len(matched)}")
        return lines
