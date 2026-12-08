"""Stateful command operations, policies, and threshold handling."""
from domain import DomainError, DIRECTIONS, ACTIVE, build_level, state_snapshot
from lexer import (InputError, require_keys, parse_uint, parse_coord,
                   parse_coord_list)
from registry import RunRegistry
from journal import JournalLog
from metrics import score_parts
from search import filter_and_rank


def _error(code):
    raise InputError(code)


class OperationEngine:
    """Dispatch table implementation for the maze command set."""

    def __init__(self):
        self.registry = RunRegistry()
        self.journal = JournalLog()

    def execute(self, command, options):
        """Run one validated command and return `(lines, stop)`."""
        handlers = {
            "INIT": self._init,
            "MOVE": self._move,
            "UNDO": self._undo,
            "STATUS": self._status,
            "SCORE": self._score,
            "LEADERBOARD": self._leaderboard,
            "EXIT": self._exit,
            "QUIT": self._exit,
        }
        handler = handlers.get(command)
        if handler is None:
            return ["ERR COMMAND"], False
        return handler(options)

    def _init(self, opts):
        require_keys(opts, ["id", "w", "h", "start", "exit"],
                     ["id", "w", "h", "start", "exit", "walls", "traps", "stars"])
        width = parse_uint(opts["w"], 2, 12, "w")
        height = parse_uint(opts["h"], 2, 12, "h")
        start = parse_coord(opts["start"])
        exit_pos = parse_coord(opts["exit"])
        walls = parse_coord_list(opts.get("walls", ""))
        traps = parse_coord_list(opts.get("traps", ""))
        stars = parse_coord_list(opts.get("stars", ""))
        level = build_level(opts["id"], width, height, start, exit_pos,
                            walls, traps, stars)
        self.registry.start(level, abandoned=True)
        self.journal.reset()
        return ([f"INIT id={level.level_id} w={width} h={height} "
                 f"start={start[0]}:{start[1]} exit={exit_pos[0]}:{exit_pos[1]} "
                 f"stars={level.star_count()} status=ACTIVE"], False)

    def _move(self, opts):
        require_keys(opts, ["dir"], ["dir"])
        direction = opts["dir"].upper()
        if direction not in DIRECTIONS:
            raise InputError("ARG", "dir")
        state = self.registry.current()
        if state is None:
            return ["ERR EMPTY"], False
        if state.status != ACTIVE:
            return ["ERR STATE"], False
        level = state.level
        dx, dy = DIRECTIONS[direction]
        x, y = state.pos
        trail = []
        terminal = None
        while True:
            nx, ny = x + dx, y + dy
            if not level.inside((nx, ny)) or (nx, ny) in level.walls:
                break
            x, y = nx, ny
            trail.append((x, y))
            if (x, y) in level.traps:
                terminal = "TRAPPED"
                break
            if (x, y) == level.exit:
                terminal = "CLEARED"
                break
        if not trail:
            return ["ERR BLOCKED"], False
        self.journal.record(f"MOVE {direction}", state)
        for cell in trail:
            state.ticks += 1
            if cell in level.stars:
                state.collected.add(cell)
        state.pos = trail[-1]
        state.moves += 1
        if terminal is not None:
            state.status = terminal
            parts = score_parts(state)
            self.registry.finalize(state, parts["score"])
        stars = len(state.collected)
        return ([f"MOVE dir={direction} steps={len(trail)} ticks={state.ticks} "
                 f"pos={state.pos[0]}:{state.pos[1]} stars={stars}/"
                 f"{level.star_count()} status={state.status}"], False)

    def _undo(self, opts):
        require_keys(opts, [], ["steps"])
        requested = parse_uint(opts.get("steps", "1"), 1, 50, "steps")
        state = self.registry.current()
        if state is None or self.journal.size() == 0:
            return ["ERR EMPTY"], False
        if state.finalized:
            self.registry.revoke(state.run_id)
        actual, _labels = self.journal.undo(state, requested)
        return ([f"UNDO requested={requested} restored={actual} "
                 f"ticks={state.ticks} status={state.status}"], False)

    def _status(self, opts):
        require_keys(opts, [], [])
        state = self.registry.current()
        if state is None:
            return ["ERR EMPTY"], False
        parts = score_parts(state)
        level = state.level
        return ([f"STATE id={level.level_id} status={state.status} "
                 f"pos={state.pos[0]}:{state.pos[1]} "
                 f"exit={level.exit[0]}:{level.exit[1]} ticks={state.ticks} "
                 f"moves={state.moves} stars={len(state.collected)}/"
                 f"{level.star_count()} undo={self.journal.size()} "
                 f"score={parts['score']}"], False)

    def _score(self, opts):
        require_keys(opts, [], [])
        state = self.registry.current()
        if state is None:
            return ["ERR EMPTY"], False
        parts = score_parts(state)
        return ([f"SCORE id={state.level.level_id} status={state.status} "
                 f"score={parts['score']} base={parts['base']} "
                 f"efficiency={parts['efficiency']} "
                 f"completion={parts['completion']} "
                 f"penalty={parts['penalty']}"], False)

    def _leaderboard(self, opts):
        require_keys(opts, [], ["top", "min", "max"])
        top = parse_uint(opts.get("top", "5"), 1, 20, "top")
        minimum = parse_uint(opts.get("min", "0"), 0, 1000000, "min")
        maximum = parse_uint(opts.get("max", "1000000"), 0, 1000000, "max")
        if minimum > maximum:
            raise InputError("ARG", "range")
        rows = filter_and_rank(self.registry.records(), top, minimum, maximum)
        lines = [f"LEADERBOARD results={len(rows)}"]
        for rank, row in enumerate(rows, 1):
            lines.append(f"{rank} id={row['id']} score={row['score']} "
                         f"ticks={row['ticks']} moves={row['moves']} "
                         f"stars={row['stars']}")
        return lines, False

    def _exit(self, opts):
        require_keys(opts, [], [])
        return ["BYE"], True
