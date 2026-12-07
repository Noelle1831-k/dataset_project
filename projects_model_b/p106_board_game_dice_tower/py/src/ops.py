"""Stateful command operations and policy enforcement."""

from domain import MAX_DICE, MAX_SEED, MAX_SIDES, Config, build_roll, valid_face
from journal import JournalLog
from lexer import ParseError, decode_int, decode_name
from metrics import compute_stats, stats_line
from registry import Registry
from search import filter_rolls, rank_rolls


class OperationEngine:
    """Coordinates repository mutations, search, metrics, and journal replay."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.sequence = 0
        self.next_roll = 1

    def require_state(self):
        if not self.registry.initialized():
            raise ParseError("STATE")

    def op_init(self, fields):
        wanted = {"tower", "dice", "sides", "seed"}
        if set(fields) != wanted:
            raise ParseError("ARG")
        tower = decode_name(fields["tower"])
        dice = decode_int(fields["dice"], 1, MAX_DICE)
        sides = decode_int(fields["sides"], 2, MAX_SIDES)
        seed = decode_int(fields["seed"], 0, MAX_SEED)
        config = Config(tower, dice, sides, seed)
        self.registry.reset(config)
        self.journal.clear()
        self.sequence = 0
        self.next_roll = 1
        return "OK INIT tower=%s dice=%d sides=%d seed=%d" % (
            tower, dice, sides, seed,
        )

    def op_roll(self, fields):
        if set(fields) != {"player"}:
            raise ParseError("ARG")
        player = decode_name(fields["player"])
        self.require_state()
        self.journal.record(self.registry, self.sequence, self.next_roll)
        self.sequence += 1
        pid = self.registry.player_id(player)
        roll = build_roll(self.registry.config, self.next_roll, player, pid, self.sequence)
        self.registry.add(roll)
        self.next_roll += 1
        return "ROLL id=%d player=%s dice=%s total=%d best=%d" % (
            roll.roll_id, roll.player, roll.csv(), roll.total, roll.best,
        )

    def op_inspect(self, fields):
        if set(fields) != {"id"}:
            raise ParseError("ARG")
        roll_id = decode_int(fields["id"], 1, 1000000)
        self.require_state()
        roll = self.registry.get(roll_id)
        if roll is None:
            raise ParseError("NOT_FOUND")
        return "INSPECT id=%d player=%s dice=%s total=%d best=%d" % (
            roll.roll_id, roll.player, roll.csv(), roll.total, roll.best,
        )

    def op_filter(self, fields):
        allowed = {"player", "min_total", "max_total", "face"}
        if not set(fields).issubset(allowed):
            raise ParseError("ARG")
        self.require_state()
        player = None
        if "player" in fields:
            player = decode_name(fields["player"])
        minimum = decode_int(fields.get("min_total", "0"), 0, 1000000)
        maximum = decode_int(fields.get("max_total", "1000000"), 0, 1000000)
        if minimum > maximum:
            raise ParseError("RANGE")
        face = None
        if "face" in fields:
            face = decode_int(fields["face"], 1, self.registry.config.sides)
            if not valid_face(face, self.registry.config.sides):
                raise ParseError("RANGE")
        chosen = filter_rolls(self.registry.all_rolls(), player, minimum, maximum, face)
        ids = ",".join(str(roll.roll_id) for roll in chosen) if chosen else "-"
        return "FILTER count=%d ids=%s" % (len(chosen), ids)

    def op_leaderboard(self, fields):
        if set(fields) != {"top"}:
            raise ParseError("ARG")
        top = decode_int(fields["top"], 1, 10)
        self.require_state()
        ranked = rank_rolls(self.registry.all_rolls(), top)
        if not ranked:
            return "LEADERBOARD empty"
        lines = []
        for index, roll in enumerate(ranked, 1):
            lines.append("RANK %d id=%d player=%s total=%d best=%d" % (
                index, roll.roll_id, roll.player, roll.total, roll.best,
            ))
        return "\n".join(lines)

    def op_undo(self, fields):
        if set(fields) != {"n"}:
            raise ParseError("ARG")
        count = decode_int(fields["n"], 1, 4)
        self.require_state()
        active = self.registry.active_count()
        if active == 0:
            raise ParseError("EMPTY")
        if count > active:
            raise ParseError("RANGE")
        removed, sequence, next_roll = self.journal.rollback(count, self.registry)
        self.sequence = sequence
        self.next_roll = next_roll
        return "UNDO removed=%d active=%d" % (removed, self.registry.active_count())

    def op_stats(self, fields):
        if fields:
            raise ParseError("ARG")
        self.require_state()
        stats = compute_stats(self.registry.all_rolls())
        return stats_line(stats)
