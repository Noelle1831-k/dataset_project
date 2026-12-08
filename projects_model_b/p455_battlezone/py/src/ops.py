"""Stateful arena operations and policy enforcement."""
import domain
import lexer
from journal import JournalLog
from metrics import ranking_lines, summary_lines
from registry import Repository
from search import filter_tanks, rank_tanks


class OperationEngine:
    """Applies validated commands to one repository and its journal."""

    def __init__(self):
        self.repo = Repository()
        self.journal = JournalLog()

    def _err(self, code):
        return ["ERR " + code]

    def _args(self, tokens, allowed, required):
        return lexer.decode_args(tokens, allowed, required)

    def execute(self, command, tokens):
        """Route a parsed command to its stateful operation."""
        if command == "INIT":
            return self.init(tokens)
        if command == "REGISTER":
            return self.register(tokens)
        if command == "MOVE":
            return self.move(tokens)
        if command == "FIRE":
            return self.fire(tokens)
        if command == "FILTER":
            return self.filter(tokens)
        if command == "UNDO":
            return self.undo(tokens)
        if command == "REPORT":
            return self.report(tokens)
        return self._err("UNKNOWN_CMD")

    def init(self, tokens):
        """Reset the arena to a validated square size."""
        args, err = self._args(tokens, {"size"}, ("size",))
        if err:
            return self._err(err)
        size = lexer.parse_int(args["size"], 2, 200)
        if size is None:
            return self._err("BAD_ARG")
        self.repo.reset(size)
        self.journal.clear()
        return ["OK INIT size=%d" % size]

    def register(self, tokens):
        """Validate and insert a fresh tank."""
        args, err = self._args(tokens, {"id", "kind", "x", "y"},
                               ("id", "kind", "x", "y"))
        if err:
            return self._err(err)
        if not self.repo.ready():
            return self._err("NO_ARENA")
        ident = lexer.parse_ident(args["id"])
        kind = lexer.parse_kind(args["kind"])
        x = lexer.parse_int(args["x"], 0, self.repo.size - 1)
        y = lexer.parse_int(args["y"], 0, self.repo.size - 1)
        if ident is None or kind is None or x is None or y is None:
            return self._err("BAD_ARG")
        if self.repo.get(ident) is not None:
            return self._err("DUPLICATE")
        tank = domain.build_tank(ident, kind, x, y)
        frame = self.repo.snapshot()
        self.repo.add(tank)
        self.journal.record(frame)
        return ["OK REGISTER id=%s kind=%s hp=%d" % (ident, kind, tank.hp)]

    def move(self, tokens):
        """Apply a bounded Manhattan move and clamp to the arena."""
        args, err = self._args(tokens, {"id", "dx", "dy"},
                               ("id", "dx", "dy"))
        if err:
            return self._err(err)
        if not self.repo.ready():
            return self._err("NO_ARENA")
        ident = lexer.parse_ident(args["id"])
        dx = lexer.parse_int(args["dx"], -10, 10)
        dy = lexer.parse_int(args["dy"], -10, 10)
        if ident is None or dx is None or dy is None:
            return self._err("BAD_ARG")
        tank = self.repo.get(ident)
        if tank is None:
            return self._err("NOT_FOUND")
        if not tank.alive:
            return self._err("DEAD")
        steps = abs(dx) + abs(dy)
        if steps == 0 or steps > tank.speed:
            return self._err("BAD_MOVE")
        frame = self.repo.snapshot()
        tank.x = min(max(tank.x + dx, 0), self.repo.size - 1)
        tank.y = min(max(tank.y + dy, 0), self.repo.size - 1)
        self.repo.turn += 1
        self.journal.record(frame)
        return ["OK MOVE id=%s x=%d y=%d turn=%d" %
                (ident, tank.x, tank.y, self.repo.turn)]

    def fire(self, tokens):
        """Resolve deterministic range damage and destruction scoring."""
        args, err = self._args(tokens, {"id", "target"}, ("id", "target"))
        if err:
            return self._err(err)
        if not self.repo.ready():
            return self._err("NO_ARENA")
        ident = lexer.parse_ident(args["id"])
        target_id = lexer.parse_ident(args["target"])
        if ident is None or target_id is None:
            return self._err("BAD_ARG")
        attacker = self.repo.get(ident)
        target = self.repo.get(target_id)
        if attacker is None or target is None:
            return self._err("NOT_FOUND")
        if ident == target_id:
            return self._err("SELF")
        if not attacker.alive or not target.alive:
            return self._err("DEAD")
        distance = abs(attacker.x - target.x) + abs(attacker.y - target.y)
        if distance > 6:
            return self._err("RANGE")
        frame = self.repo.snapshot()
        damage = attacker.power + 2 * (6 - distance)
        target.hp = max(0, target.hp - damage)
        target.alive = target.hp > 0
        attacker.shots += 1
        if target.alive:
            attacker.score += damage
        else:
            attacker.kills += 1
            attacker.score += 100 + target.max_hp
        self.repo.turn += 1
        self.journal.record(frame)
        return ["OK FIRE attacker=%s target=%s damage=%d target_hp=%d destroyed=%s turn=%d" %
                (ident, target_id, damage, target.hp,
                 "true" if not target.alive else "false", self.repo.turn)]

    def filter(self, tokens):
        """Select living tanks with an optional kind predicate."""
        args, err = self._args(tokens, {"kind", "alive"}, ())
        if err:
            return self._err(err)
        if not self.repo.ready():
            return self._err("NO_ARENA")
        kind = None if "kind" not in args else lexer.parse_kind(args["kind"])
        alive_only = True
        if "alive" in args:
            alive_only = lexer.parse_bool(args["alive"])
        if ("kind" in args and kind is None) or alive_only is None:
            return self._err("BAD_ARG")
        if "kind" not in args and "alive" not in args:
            return self._err("BAD_ARG")
        rows = filter_tanks(self.repo.all(), kind, alive_only)
        return [tank.render() for tank in rows] + ["OK FILTER count=%d" % len(rows)]

    def undo(self, tokens):
        """Restore a validated number of pre-mutation frames."""
        args, err = self._args(tokens, {"steps"}, ("steps",))
        if err:
            return self._err(err)
        if not self.repo.ready():
            return self._err("NO_ARENA")
        steps = lexer.parse_int(args["steps"], 1, 4096)
        if steps is None:
            return self._err("BAD_ARG")
        state = self.journal.rewind(steps)
        if state is None:
            return self._err("NO_HISTORY")
        self.repo.restore(state)
        return ["OK UNDO steps=%d turn=%d tanks=%d" %
                (steps, self.repo.turn, self.repo.count())]

    def report(self, tokens):
        """Emit deterministic aggregate or leaderboard reports."""
        args, err = self._args(tokens, {"mode", "top"}, ("mode",))
        if err:
            return self._err(err)
        if not self.repo.ready():
            return self._err("NO_ARENA")
        mode = args["mode"].lower()
        if mode == "summary":
            if "top" in args:
                return self._err("BAD_ARG")
            return summary_lines(self.repo) + ["OK REPORT mode=summary"]
        if mode == "ranking":
            top = 3 if "top" not in args else lexer.parse_int(args["top"], 1, 10)
            if top is None:
                return self._err("BAD_ARG")
            rows = rank_tanks(self.repo.all(), top)
            return ranking_lines(rows) + ["OK REPORT mode=ranking count=%d" % len(rows)]
        return self._err("BAD_ARG")
