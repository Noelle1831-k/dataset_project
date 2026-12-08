"""Stateful mutation policy for drift registry operations."""
import lexer
import domain
from journal import JournalLog
from registry import Repository


class OperationEngine:
    """Coordinates validation, mutation and journal policy."""

    def __init__(self):
        self.repository = Repository()
        self.journal = JournalLog()

    @staticmethod
    def _decode(tokens, names):
        fields = lexer.parse_fields(tokens)
        error = lexer.require_fields(fields, names)
        return fields, error

    def register(self, tokens):
        """Create a run after all syntactic and domain checks."""
        fields, error = self._decode(tokens, ("driver", "car", "speed", "angle", "combo"))
        if error:
            return ["ERR " + error]
        driver = lexer.parse_word(fields["driver"])
        speed = lexer.parse_int(fields["speed"], 0, 300)
        angle = lexer.parse_int(fields["angle"], 0, 90)
        combo = lexer.parse_int(fields["combo"], 1, 20)
        if driver is None or speed is None or angle is None or combo is None:
            return ["ERR BAD_ARG"]
        if fields["car"] not in domain.CAR_NAMES:
            return ["ERR BAD_ARG"]
        if self.repository.contains(driver):
            return ["ERR DUPLICATE"]
        run = domain.build_run(driver, fields["car"], speed, angle, combo)
        self.journal.record("REGISTER", self.repository)
        self.repository.put(run)
        return [
            "OK REGISTER driver=%s car=%s score=%d class=%s"
            % (run.driver, run.car, run.score, run.grade)
        ]

    def update(self, tokens):
        """Re-score an existing run while preserving its car choice."""
        fields, error = self._decode(tokens, ("driver", "speed", "angle", "combo"))
        if error:
            return ["ERR " + error]
        driver = lexer.parse_word(fields["driver"])
        speed = lexer.parse_int(fields["speed"], 0, 300)
        angle = lexer.parse_int(fields["angle"], 0, 90)
        combo = lexer.parse_int(fields["combo"], 1, 20)
        if driver is None or speed is None or angle is None or combo is None:
            return ["ERR BAD_ARG"]
        old = self.repository.fetch(driver)
        if old is None:
            return ["ERR NOT_FOUND"]
        self.journal.record("UPDATE", self.repository)
        run = domain.build_run(driver, old.car, speed, angle, combo)
        self.repository.put(run)
        return ["OK UPDATE driver=%s score=%d class=%s" % (run.driver, run.score, run.grade)]

    def remove(self, tokens):
        """Delete one existing driver run."""
        fields, error = self._decode(tokens, ("driver",))
        if error:
            return ["ERR " + error]
        driver = lexer.parse_word(fields["driver"])
        if driver is None:
            return ["ERR BAD_ARG"]
        if not self.repository.contains(driver):
            return ["ERR NOT_FOUND"]
        self.journal.record("REMOVE", self.repository)
        self.repository.drop(driver)
        return ["OK REMOVE driver=" + driver]

    def rollback(self, tokens):
        """Rewind a bounded number of recorded registry snapshots."""
        fields, error = self._decode(tokens, ("steps",))
        if error:
            return ["ERR " + error]
        steps = lexer.parse_int(fields["steps"], 1, 50)
        if steps is None:
            return ["ERR BAD_ARG"]
        if self.journal.depth() == 0:
            return ["ERR EMPTY"]
        applied = self.journal.rollback(self.repository, steps)
        return ["OK ROLLBACK applied=%d count=%d" % (applied, self.repository.count())]
