"""Stateful maze operations, policy rules and threshold transitions."""

import domain
import metrics
import search
from lexer import LexError


class OperationEngine:
    """Coordinates registry, journal, geometry and presentation state."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def init(self, level, budget):
        """Create a fresh expedition and report its fixed geometry."""
        run = self.registry.create(level, budget)
        return ("OK INIT run=R%d level=%d budget=%d size=%dx%d "
                "start=0,0 exit=%d,%d" %
                (run.run_id, run.level, run.budget, run.height, run.width,
                 run.exit_r, run.exit_c))

    def _find(self, run_id):
        run = self.registry.get(run_id)
        if run is None:
            raise LexError("NOT_FOUND")
        return run

    def move(self, run_id, direction):
        """Apply one cardinal step, trap cost and terminal status transition."""
        run = self._find(run_id)
        if not run.active:
            raise LexError("STATE")
        delta = {"N": (-1, 0), "E": (0, 1), "S": (1, 0), "W": (0, -1)}
        row = run.pos_r + delta[direction][0]
        col = run.pos_c + delta[direction][1]
        if not domain.in_bounds(run, row, col):
            raise LexError("BOUNDS")
        tile = domain.tile_type(run, row, col)
        if tile == "WALL":
            raise LexError("WALL")
        self.journal.record(run.run_id, domain.snapshot(run))
        run.pos_r, run.pos_c = row, col
        run.steps += 1
        cost = 1
        if tile == "TRAP":
            run.traps += 1
            cost += 2
        run.energy = max(0, run.energy - cost)
        if tile == "EXIT":
            run.status = domain.ESCAPED
        elif run.energy == 0:
            run.status = domain.EXHAUSTED
        else:
            run.status = domain.ACTIVE
        if not domain.invariant_holds(run):
            raise LexError("STATE")
        line = ("OK MOVE run=R%d pos=%d,%d tile=%s steps=%d energy=%d status=%s"
                % (run.run_id, run.pos_r, run.pos_c, tile, run.steps,
                   run.energy, run.status))
        if run.status == domain.ESCAPED:
            line += " score=%d" % metrics.score_run(run)
        return line

    def undo(self, run_id, count):
        """Replay snapshots backwards to restore prior expedition state."""
        run = self._find(run_id)
        if not self.journal.can_revert(run_id, count):
            raise LexError("EMPTY")
        restored = 0
        for saved in self.journal.revert(run_id, count):
            domain.restore(run, saved)
            restored += 1
        return ("OK UNDO run=R%d reverted=%d pos=%d,%d steps=%d energy=%d status=%s"
                % (run.run_id, restored, run.pos_r, run.pos_c, run.steps,
                   run.energy, run.status))

    def inspect(self, run_id, cell=None):
        """Report current state or a single resolved maze tile."""
        run = self._find(run_id)
        if cell is not None:
            if not domain.in_bounds(run, cell[0], cell[1]):
                raise LexError("BOUNDS")
            tile = domain.tile_type(run, cell[0], cell[1])
            return ("OK INSPECT run=R%d cell=%d,%d type=%s"
                    % (run.run_id, cell[0], cell[1], tile))
        return ("OK INSPECT run=R%d pos=%d,%d tile=%s steps=%d energy=%d "
                "traps=%d status=%s" %
                (run.run_id, run.pos_r, run.pos_c,
                 domain.tile_type(run, run.pos_r, run.pos_c), run.steps,
                 run.energy, run.traps, run.status))

    def score(self, run_id):
        """Return the deterministic integer score for any lifecycle state."""
        run = self._find(run_id)
        value = metrics.score_run(run)
        return ("OK SCORE run=R%d value=%d status=%s steps=%d energy=%d traps=%d"
                % (run.run_id, value, run.status, run.steps, run.energy, run.traps))

    def stats(self):
        """Roll up repository statistics and emit the top-three leaderboard."""
        runs = self.registry.all_runs()
        active = len(search.by_status(runs, domain.ACTIVE))
        escaped = len(search.by_status(runs, domain.ESCAPED))
        exhausted = len(search.by_status(runs, domain.EXHAUSTED))
        median_steps = metrics.median_value([item.steps for item in runs])
        p90_steps = metrics.percentile([item.steps for item in runs], 90)
        outliers = metrics.count_outliers([item.steps for item in runs], median_steps)
        average = metrics.mean_value([metrics.score_run(item) for item in runs])
        leader = metrics.format_ranking(search.rank_runs(runs, 3))
        return ("OK STATS runs=%d active=%d escaped=%d exhausted=%d avg_score=%d "
                "median_steps=%d p90_steps=%d outliers=%d top=%s" %
                (len(runs), active, escaped, exhausted, average, median_steps,
                 p90_steps, outliers, leader))
