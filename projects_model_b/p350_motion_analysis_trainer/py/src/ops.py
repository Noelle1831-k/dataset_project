"""Stateful domain operations, policy thresholds and journaled replay."""

from domain import ANGLE_MAX, ANGLE_MIN, TICK_MAX, TICK_MIN, DomainError, build_athlete
from journal import new_journal
from lexer import LexError, decode_int, decode_name, decode_word, parse_line
import metrics
from registry import new_repository


class OperationEngine:
    """Coordinates the repository, the journal and technique evaluation."""

    def __init__(self):
        self.repo = new_repository()
        self.journal = new_journal()

    def register(self, args):
        """Register a new athlete and journal the normalized command."""
        aid = decode_name(args[0])
        sport = decode_word(args[1])
        self.apply_register(aid, sport, True)
        return ["OK REGISTER id={0} sport={1}".format(aid, sport)]

    def capture(self, args):
        """Capture one joint angle sample for a registered athlete."""
        aid = decode_name(args[0])
        tick = decode_int(args[1], TICK_MIN, TICK_MAX)
        joint = decode_word(args[2])
        angle = decode_int(args[3], ANGLE_MIN, ANGLE_MAX)
        accuracy = self.apply_capture(aid, tick, joint, angle, True)
        return [
            "OK CAPTURE id={0} tick={1} joint={2} angle={3} accuracy={4}".format(
                aid, tick, joint, angle, accuracy
            )
        ]

    def evaluate(self, args):
        """Evaluate the cached sample stream and emit the EVAL line."""
        aid = decode_name(args[0])
        athlete = self.repo.get(aid)
        return [metrics.format_eval(aid, metrics.describe(athlete))]

    def report(self, args):
        """Emit the detailed order-statistics report for one athlete."""
        aid = decode_name(args[0])
        athlete = self.repo.get(aid)
        return [metrics.format_report(aid, metrics.describe(athlete))]

    def apply_register(self, aid, sport, record):
        """Insert an athlete entity, optionally journaling the command."""
        athlete = build_athlete(aid, sport)
        self.repo.add(athlete)
        if record:
            self.journal.record("REGISTER", [aid, sport])
        return athlete

    def apply_capture(self, aid, tick, joint, angle, record):
        """Append a sample after resolving the athlete and joint policy."""
        athlete = self.repo.get(aid)
        accuracy = self.repo.store_sample(athlete, tick, joint, angle)
        if record:
            self.journal.record("CAPTURE", [aid, str(tick), joint, str(angle)])
        return accuracy

    def rollback(self, args):
        """Undo the newest k mutating commands and replay the remainder."""
        depth = decode_int(args[0], 1, TICK_MAX)
        remaining = self.journal.truncate(depth)
        self.rebuild()
        return ["OK ROLLBACK undone={0} seq={1}".format(depth, remaining)]

    def rebuild(self):
        """Rebuild the registry from scratch by replaying journal entries."""
        self.repo = new_repository()
        for entry in self.journal.snapshot():
            command, tokens = parse_line(entry)
            self.replay(command, tokens)

    def replay(self, command, tokens):
        """Execute one journaled command without recording it again."""
        if command == "REGISTER":
            self.apply_register(decode_name(tokens[0]), decode_word(tokens[1]), False)
        elif command == "CAPTURE":
            self.apply_capture(
                decode_name(tokens[0]),
                decode_int(tokens[1], TICK_MIN, TICK_MAX),
                decode_word(tokens[2]),
                decode_int(tokens[3], ANGLE_MIN, ANGLE_MAX),
                False,
            )
        else:
            raise DomainError("UNKNOWN_CMD")
        return None


def new_engine():
    """Factory returning a primed operation engine."""
    return OperationEngine()
