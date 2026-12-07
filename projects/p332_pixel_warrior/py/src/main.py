"""Entry point and command dispatcher for the Pixel Warrior CLI."""

import sys

from analytics import state_lines, stats_lines
from history import UndoLog
from mutations import spawn, strike, upgrade, wave
from parser import in_range, parse_int, tokenize
from query import list_enemies
from ranking import top_enemies
from store import Game

KNOWN = ("INIT", "SPAWN", "STRIKE", "UPGRADE", "WAVE", "UNDO", "LIST",
         "TOP", "STATE", "STATS", "QUIT")

MUTATIONS = {"SPAWN": spawn, "STRIKE": strike, "UPGRADE": upgrade, "WAVE": wave}


def run_mutation(game, log, verb, args):
    """Snapshot first so a successful transition can always be rolled back."""
    handler = MUTATIONS[verb]
    saved = game.snapshot()
    lines, err = handler(game, args)
    if err is not None:
        return ["ERR " + err]
    log.push(saved, verb)
    return lines


def execute(game, log, tokens):
    """Dispatch one tokenized command and return its output lines."""
    verb = tokens[0]
    args = tokens[1:]
    if verb not in KNOWN:
        return ["ERR CMD"]
    if not game.started and verb != "INIT":
        return ["ERR NOT_INIT"]
    if verb == "INIT":
        if len(args) != 2:
            return ["ERR ARG"]
        waves = parse_int(args[0])
        hp = parse_int(args[1])
        if waves is None or hp is None:
            return ["ERR ARG"]
        if not in_range(waves, 1, 20) or not in_range(hp, 1, 100000):
            return ["ERR RANGE"]
        game.reset(waves, hp)
        log.clear()
        return ["OK INIT wave=1 max_waves=%d hp=%d atk=%d score=0 coins=%d" % (
            waves, hp, game.atk, game.coins)]
    if verb in MUTATIONS:
        return run_mutation(game, log, verb, args)
    if verb == "UNDO":
        if len(args) != 0:
            return ["ERR ARG"]
        frame = log.pop()
        if frame is None:
            return ["ERR EMPTY"]
        game.restore(frame["snapshot"])
        return ["OK UNDO cmd=%s wave=%d hp=%d score=%d coins=%d" % (
            frame["verb"], game.wave, game.hp, game.score, game.coins)]
    if verb == "LIST":
        lines, err = list_enemies(game, args)
        if err is not None:
            return ["ERR " + err]
        return lines
    if verb == "TOP":
        lines, err = top_enemies(game, args)
        if err is not None:
            return ["ERR " + err]
        return lines
    if verb == "STATE":
        if len(args) != 0:
            return ["ERR ARG"]
        return state_lines(game, log.depth())
    if verb == "STATS":
        if len(args) != 0:
            return ["ERR ARG"]
        return stats_lines(game, log.depth())
    return ["ERR CMD"]


def main():
    game = Game()
    log = UndoLog()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) > 1:
                print("ERR ARG")
                continue
            print("OK QUIT")
            break
        for line in execute(game, log, tokens):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
