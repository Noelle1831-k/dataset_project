"""Undo stack: full-state snapshots recorded before every MOVE attempt."""

MAX_HISTORY = 8192

FIELDS = 15


def pack(game, cr=-1, cc=-1, ct=-1):
    return (
        game.pr,
        game.pc,
        game.score,
        game.ticks,
        game.moves,
        game.blocked,
        game.completed,
        game.stars,
        game.tot_ticks,
        game.tot_moves,
        game.tot_blocked,
        game.tot_stars,
        cr,
        cc,
        ct,
    )


def unpack(game, entry):
    game.pr = entry[0]
    game.pc = entry[1]
    game.score = entry[2]
    game.ticks = entry[3]
    game.moves = entry[4]
    game.blocked = entry[5]
    game.completed = entry[6]
    game.stars = entry[7]
    game.tot_ticks = entry[8]
    game.tot_moves = entry[9]
    game.tot_blocked = entry[10]
    game.tot_stars = entry[11]
    if entry[14] >= 0:
        game.put(entry[12], entry[13], entry[14])


class History:
    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def record(self, game, cr=-1, cc=-1, ct=-1):
        if len(self.entries) >= MAX_HISTORY:
            self.entries.pop(0)
        self.entries.append(pack(game, cr, cc, ct))

    def undo(self, game):
        if not self.entries:
            return None
        entry = self.entries.pop()
        unpack(game, entry)
        return "UNDO %d %d %d %d" % (game.pr, game.pc, game.score, game.ticks)
