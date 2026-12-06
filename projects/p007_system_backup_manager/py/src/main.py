"""System Backup Manager line-protocol CLI (stdin -> stdout)."""
import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from store import Vault


class Engine:
    """Command router over one vault plus its undo journal."""

    def __init__(self):
        self.vault = Vault()
        self.history = history.History()

    def stats(self, tokens):
        if len(tokens) != 1:
            return [parser.ERR_ARGS]
        vols = ranking.sorted_volumes(self.vault)
        logical, stored = analytics.vault_totals(vols)
        best = ranking.rank_best(vols)
        best_id = best.vid if best is not None else "-"
        header = "STATS volumes=%d snaps=%d logical=%d stored=%d best=%s" % (
            len(vols),
            self.vault.count_snaps(),
            logical,
            stored,
            best_id,
        )
        lines = [header]
        for vol in vols:
            lines.append(analytics.volume_line(vol, best))
        return lines

    def dispatch(self, tokens):
        cmd = parser.command_of(tokens)
        if cmd == "CREATE":
            return mutations.create_volume(self.vault, self.history, tokens)
        if cmd == "BACKUP":
            return mutations.take_backup(self.vault, self.history, tokens)
        if cmd == "SNAP":
            return mutations.explicit_snap(self.vault, self.history, tokens)
        if cmd == "RESTORE":
            return query.restore_simulation(self.vault, tokens)
        if cmd == "UNDO":
            if len(tokens) != 1:
                return [parser.ERR_ARGS]
            return history.undo_last(self.vault, self.history)
        if cmd == "LIST":
            return query.list_snapshots(self.vault, tokens)
        if cmd == "STATS":
            return self.stats(tokens)
        return [parser.ERR_CMD]

    def handle(self, line):
        tokens = parser.split_tokens(line)
        if not tokens:
            return None
        chunks = self.dispatch(tokens)
        if not chunks:
            return parser.ERR_ARGS
        return "\n".join(chunks)


def run(lines, engine):
    for raw in lines:
        line = raw.rstrip("\r\n")
        if not line.strip():
            continue
        tokens = parser.split_tokens(line)
        if tokens and tokens[0].upper() == "QUIT":
            break
        result = engine.handle(line)
        if result is not None:
            print(result)


def main():
    engine = Engine()
    run(sys.stdin.read().splitlines(), engine)
    return 0


if __name__ == "__main__":
    sys.exit(main())
