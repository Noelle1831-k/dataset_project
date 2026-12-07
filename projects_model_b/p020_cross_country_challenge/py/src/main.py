"""Command router and the stdin -> stdout REPL loop."""

import sys

from domain import TERRAIN
from lexer import (BAD_ARG, EMPTY, NOT_FOUND, SYNTAX, check_arity, parse_int,
                   parse_line)
from journal import JournalLog
from metrics import render_stats, summarize
from ops import OperationEngine
from registry import Repository
from search import best_by_stage, filter_results, leaderboard, scan_rig

BOARD_MAX = 20
FILTER_MAX_TIME = 1000000
STOP_VERBS = ("EXIT", "QUIT")


class Session:
    """Owns repository, journal and engine for one CLI session."""

    def __init__(self):
        self.repo = Repository()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.repo, self.journal)

    def dispatch(self, line):
        """Route one parsed line; returns (lines, stop_flag)."""
        verb = line.verb
        if verb in STOP_VERBS:
            return [], True
        if verb == "REGISTER":
            return self.engine.register(line), False
        if verb == "TUNE":
            return self.engine.tune(line), False
        if verb == "RUN":
            return self.engine.run(line), False
        if verb == "ROLLBACK":
            return self.engine.rollback(line), False
        if verb == "STATE":
            return self.state(line), False
        if verb == "BOARD":
            return self.board(line), False
        if verb == "FILTER":
            return self.filter(line), False
        if verb == "REPORT":
            return self.report(line), False
        return [SYNTAX], False

    def state(self, line):
        """STATE vid -> vehicle header, per-stage bests and totals."""
        err = check_arity(line, 1)
        if err is not None:
            return [err]
        vid = line.args[0]
        vehicle = self.repo.get(vid)
        if vehicle is None:
            return [NOT_FOUND]
        out = [vehicle.render()]
        for stage in self.repo.rig_stages(vid):
            out.append("BEST stage=%s time=%d"
                       % (stage, self.repo.best_time(vid, stage)))
        runs = scan_rig(self.repo.results, vid)
        best = runs[0]["time"] if runs else 0
        out.append("TOTAL races=%d best_time=%d" % (len(runs), best))
        return out

    def board(self, line):
        """BOARD stage k -> top-k runs for a stage."""
        err = check_arity(line, 2)
        if err is not None:
            return [err]
        stage = line.args[0].lower()
        if stage not in TERRAIN:
            return [BAD_ARG]
        limit, err = parse_int(line.args[1], 1, BOARD_MAX)
        if err is not None:
            return [err]
        ranks = leaderboard(self.repo.results, stage, limit)
        out = ["BOARD stage=%s k=%d" % (stage, limit)]
        position = 1
        for record in ranks:
            out.append("RANK %d vid=%s time=%d" % (position, record["vid"], record["time"]))
            position += 1
        out.append("BOARD END n=%d" % len(ranks))
        return out

    def filter(self, line):
        """FILTER class max_time -> range scan over the result table."""
        err = check_arity(line, 2)
        if err is not None:
            return [err]
        cls = line.args[0].lower()
        if cls not in ("all", "buggy", "truck", "rally"):
            return [BAD_ARG]
        ceiling, err = parse_int(line.args[1], 0, FILTER_MAX_TIME)
        if err is not None:
            return [err]
        hits = filter_results(self.repo.results, self.repo.vehicles, cls, ceiling)
        out = ["FILTER class=%s max_time=%d" % (cls, ceiling)]
        for record in hits:
            out.append("HIT vid=%s stage=%s time=%d"
                       % (record["vid"], record["stage"], record["time"]))
        out.append("FILTER END n=%d" % len(hits))
        return out

    def report(self, line):
        """REPORT -> aggregate statistics plus per-stage winners."""
        err = check_arity(line, 0)
        if err is not None:
            return [err]
        summary = summarize(self.repo.results)
        if summary is None:
            return [EMPTY]
        out = [render_stats(summary, self.repo.size())]
        for record in best_by_stage(self.repo.results):
            out.append("BEST stage=%s vid=%s time=%d"
                       % (record["stage"], record["vid"], record["time"]))
        return out


def run(stdin):
    """Read lines until EOF or an explicit stop verb."""
    session = Session()
    for raw in stdin:
        line = parse_line(raw)
        if line is None:
            continue
        lines, stop = session.dispatch(line)
        for text in lines:
            sys.stdout.write(text + "\n")
        if stop:
            break
    sys.stdout.flush()
    return 0


def main():
    """CLI entry point."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
