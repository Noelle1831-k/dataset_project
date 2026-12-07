"""Stateful safari operations, policy checks, and threshold triggers."""
from lexer import InputError, ensure_keys, int_arg, token_arg
from domain import build_sighting, species_base, zone_code, DomainRuleError
from registry import Registry
from journal import JournalLog
from search import select_sightings
from metrics import format_query, render_report

MAX_RESOURCE = 1000000


class OperationEngine:
    """Owns expedition resources, the sighting registry, and history."""

    def __init__(self):
        self.initialized = False
        self.registry = Registry()
        self.journal = JournalLog()
        self.energy = 0
        self.supplies = 0
        self.days = 0
        self.turn = 0
        self.credits = 0
        self.conservation = 0
        self.photos_total = 0

    def init(self, args):
        """Start a fresh expedition with resource overrides."""
        ensure_keys(args, {"energy", "supplies", "days"})
        energy = int_arg(args, "energy", False, 120, 1, MAX_RESOURCE)
        supplies = int_arg(args, "supplies", False, 40, 1, MAX_RESOURCE)
        days = int_arg(args, "days", False, 8, 1, MAX_RESOURCE)
        self.initialized = True
        self.registry.clear()
        self.journal.clear()
        self.energy = energy
        self.supplies = supplies
        self.days = days
        self.turn = 0
        self.credits = 0
        self.conservation = 0
        self.photos_total = 0
        return ["OK INIT turn=0 energy=%d supplies=%d days=%d" % (energy, supplies, days)]

    def _snapshot(self):
        """Capture all mutable state before a committed mutation."""
        return {
            "energy": self.energy,
            "supplies": self.supplies,
            "days": self.days,
            "turn": self.turn,
            "credits": self.credits,
            "conservation": self.conservation,
            "photos_total": self.photos_total,
            "registry": self.registry.to_state(),
        }

    def _restore(self, frame):
        """Apply one trusted historical snapshot."""
        self.energy = frame["energy"]
        self.supplies = frame["supplies"]
        self.days = frame["days"]
        self.turn = frame["turn"]
        self.credits = frame["credits"]
        self.conservation = frame["conservation"]
        self.photos_total = frame["photos_total"]
        self.registry.restore(frame["registry"])

    def _require(self, energy, supplies):
        """Guard the resource threshold without consuming them."""
        if self.days < 1:
            raise InputError("EXHAUSTED")
        if self.energy < energy or self.supplies < supplies:
            raise InputError("INSUFFICIENT")

    def register(self, args):
        """Validate and commit a new wildlife sighting."""
        if not self.initialized:
            raise InputError("NO_INIT")
        ensure_keys(args, {"id", "species", "zone", "count", "distance"})
        ident = int_arg(args, "id", True, 0, 1, 9999)
        count = int_arg(args, "count", True, 0, 1, 50)
        distance = int_arg(args, "distance", True, 0, 0, 99)
        species = token_arg(args, "species")
        zone = token_arg(args, "zone")
        item = build_sighting(ident, species, zone, count, distance)
        if self.registry.has(ident):
            raise InputError("DUPLICATE")
        energy_cost = 1 + distance // 10
        self._require(energy_cost, 1)
        self.journal.record(self._snapshot())
        self.registry.add(item)
        self.energy -= energy_cost
        self.supplies -= 1
        self.days -= 1
        self.turn += 1
        return [
            "OK REGISTER id=%d value=%d energy=%d supplies=%d"
            % (ident, item.value, self.energy, self.supplies)
        ]

    def act(self, args, positionals):
        """Dispatch one of the two field activities."""
        if not self.initialized:
            raise InputError("NO_INIT")
        if len(positionals) != 1:
            raise InputError("BAD_ARG")
        mode = positionals[0]
        if mode == "PHOTO":
            return self._photo(args)
        if mode == "CONSERVE":
            return self._conserve(args)
        raise InputError("BAD_ARG")

    def _photo(self, args):
        ensure_keys(args, {"id", "shots"})
        ident = int_arg(args, "id", True, 0, 1, 9999)
        shots = int_arg(args, "shots", True, 0, 1, 5)
        item = self.registry.get(ident)
        if item is None:
            raise InputError("NOT_FOUND")
        if item.photos + shots > item.max_shots:
            raise DomainRuleError("BAD_VALUE")
        self._require(shots, shots * 2)
        self.journal.record(self._snapshot())
        item.photos += shots
        self.energy -= shots
        self.supplies -= shots * 2
        self.days -= 1
        self.photos_total += shots
        self.turn += 1
        gain = shots * max(1, item.value // 8)
        self.credits += gain
        return [
            "OK PHOTO id=%d shots=%d credits=%d total_credits=%d energy=%d supplies=%d"
            % (ident, shots, gain, self.credits, self.energy, self.supplies)
        ]

    def _conserve(self, args):
        ensure_keys(args, {"id", "effort"})
        ident = int_arg(args, "id", True, 0, 1, 9999)
        effort = int_arg(args, "effort", True, 0, 1, 5)
        item = self.registry.get(ident)
        if item is None:
            raise InputError("NOT_FOUND")
        self._require(effort, effort * 2)
        gain = effort * (3 + item.count // 2)
        if item.distance <= 20:
            gain += 2
        self.journal.record(self._snapshot())
        item.conservation += gain
        self.conservation += gain
        self.energy -= effort
        self.supplies -= effort * 2
        self.days -= 1
        self.turn += 1
        return [
            "OK CONSERVE id=%d effort=%d gain=%d total_conservation=%d energy=%d supplies=%d"
            % (ident, effort, gain, self.conservation, self.energy, self.supplies)
        ]

    def query(self, args):
        """Apply optional predicates and a deterministic ranking."""
        if not self.initialized:
            raise InputError("NO_INIT")
        ensure_keys(
            args,
            {"species", "zone", "min_count", "min_value", "sort", "order", "limit", "mode"},
        )
        species = token_arg(args, "species", False, "") or None
        zone = token_arg(args, "zone", False, "") or None
        if species is not None:
            species_base(species)
        if zone is not None:
            zone_code(zone)
        mode = token_arg(args, "mode", False, "list").lower()
        if mode not in ("list", "leaderboard"):
            raise InputError("BAD_ARG")
        sort_key = token_arg(args, "sort", False, "value" if mode == "leaderboard" else "id").lower()
        order = token_arg(args, "order", False, "desc" if mode == "leaderboard" else "asc").lower()
        if sort_key not in ("id", "value", "count", "species") or order not in ("asc", "desc"):
            raise InputError("BAD_ARG")
        limit = None
        if "limit" in args:
            limit = int_arg(args, "limit", True, 0, 1, 1000)
        min_count = int_arg(args, "min_count", False, 0, 0, 50)
        min_value = int_arg(args, "min_value", False, 0, 0, 100000)
        rows = select_sightings(
            self.registry.all(), species, zone, min_count, min_value, sort_key, order, limit
        )
        return format_query(rows)

    def rollback(self, args):
        """Replay a selected number of pre-mutation frames."""
        if not self.initialized:
            raise InputError("NO_INIT")
        ensure_keys(args, {"steps"})
        steps = int_arg(args, "steps", False, 1, 1, 100)
        frame = self.journal.take(steps)
        if frame is None:
            raise InputError("EMPTY")
        self._restore(frame)
        return ["OK ROLLBACK steps=%d turn=%d" % (steps, self.turn)]

    def report(self, args):
        """Render the current expedition and aggregate metrics."""
        if not self.initialized:
            raise InputError("NO_INIT")
        if args:
            raise InputError("BAD_ARG")
        return render_report(self)
