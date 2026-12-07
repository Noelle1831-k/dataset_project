"""Command table, validation, and the stdin/stdout event loop."""

import sys
import domain
import lexer
import metrics
import ops
from domain import MODES, REPORTS
from journal import Journal
from registry import Registry


def _commit(state, journal, held, err, lines):
    if err:
        return err, []
    journal.push(held)
    for line in lines:
        journal.note(line)
    return None, lines


def dispatch(state, journal, tokens):
    cmd = tokens[0].upper()
    if cmd in ("EXIT", "QUIT"):
        return state, journal, ["BYE"], True
    if cmd == "INIT":
        err = lexer.need(tokens, 3, "INIT <sector> <difficulty>")
        if err:
            return state, journal, [err], False
        ok = lexer.valid_name(tokens[1])
        difficulty, err = lexer.decode_int(tokens[2], 1, 5, "difficulty")
        if not ok:
            return state, journal, ["ERR SYNTAX sector invalid"], False
        if err:
            return state, journal, [err], False
        state = domain.State().reset(tokens[1], difficulty)
        journal = Journal()
        return state, journal, ["OK INIT sector=%s difficulty=%d hull=100 shield=0 tick=0" %
                                (tokens[1], difficulty)], False
    if not state.active():
        return state, journal, ["ERR STATE arena unavailable"], False
    if cmd == "SPAWN":
        err = lexer.need(tokens, 6, "SPAWN <id> <hp> <armor> <lane> <speed>")
        if err:
            return state, journal, [err], False
        if not lexer.valid_name(tokens[1]):
            return state, journal, ["ERR SYNTAX id invalid"], False
        hp, e1 = lexer.decode_int(tokens[2], 1, 200, "hp")
        armor, e2 = lexer.decode_int(tokens[3], 0, 50, "armor")
        lane, e3 = lexer.decode_int(tokens[4], 0, 7, "lane")
        speed, e4 = lexer.decode_int(tokens[5], 1, 10, "speed")
        first = e1 or e2 or e3 or e4
        if first:
            return state, journal, [first], False
        held = state.clone()
        err, lines = ops.spawn(state, tokens[1], hp, armor, lane, speed)
        err, lines = _commit(state, journal, held, err, lines)
        return state, journal, ([err] if err else lines), False
    if cmd == "FIRE":
        err = lexer.need(tokens, 4, "FIRE <id> <power> <FOCUS|SPREAD>")
        if err:
            return state, journal, [err], False
        power, e1 = lexer.decode_int(tokens[2], 1, 20, "power")
        if e1:
            return state, journal, [e1], False
        word, e2 = lexer.upper_word(tokens[3], ("FOCUS", "SPREAD"))
        if e2:
            return state, journal, [e2], False
        held = state.clone()
        err, lines = ops.fire(state, tokens[1], power, word == "FOCUS")
        err, lines = _commit(state, journal, held, err, lines)
        return state, journal, ([err] if err else lines), False
    if cmd == "SHIELD":
        err = lexer.need(tokens, 3, "SHIELD <RAISE|DEFLECT|RECHARGE> <amount>")
        if err:
            return state, journal, [err], False
        word, e1 = lexer.upper_word(tokens[1], MODES)
        amount, e2 = lexer.decode_int(tokens[2], 1, 50, "amount")
        if e1 or e2:
            return state, journal, [e1 or e2], False
        held = state.clone()
        err, lines = ops.shield(state, word, amount)
        err, lines = _commit(state, journal, held, err, lines)
        return state, journal, ([err] if err else lines), False
    if cmd == "TICK":
        err = lexer.need(tokens, 2, "TICK <n>")
        if err:
            return state, journal, [err], False
        count, e1 = lexer.decode_int(tokens[1], 1, 50, "ticks")
        if e1:
            return state, journal, [e1], False
        held = state.clone()
        err, lines = ops.tick(state, count)
        err, lines = _commit(state, journal, held, err, lines)
        return state, journal, ([err] if err else lines), False
    if cmd == "UNDO":
        err = lexer.need(tokens, 2, "UNDO <n>")
        if err:
            return state, journal, [err], False
        count, e1 = lexer.decode_int(tokens[1], 1, 20, "steps")
        if e1:
            return state, journal, [e1], False
        restored, actual = journal.rollback(state, count)
        if actual == 0:
            return state, journal, ["ERR EMPTY no snapshots"], False
        restored.undo_ops = state.undo_ops + 1
        return restored, journal, ["OK UNDO steps=%d tick=%d score=%d" %
                                   (actual, restored.tick, restored.score)], False
    if cmd == "REPORT":
        err = lexer.need(tokens, 2, "REPORT <" + "|".join(REPORTS) + ">")
        if err:
            return state, journal, [err], False
        word, e1 = lexer.upper_word(tokens[1], REPORTS)
        if e1:
            return state, journal, [e1], False
        if word == "STATE":
            return state, journal, [metrics.format_state(state)], False
        if word == "SCORE":
            return state, journal, [metrics.format_score(state)], False
        if word == "STATS":
            return state, journal, [metrics.format_stats(state)], False
        if word == "LANES":
            return state, journal, metrics.format_lanes(Registry(state).lane_rows()), False
        return state, journal, journal.recent(), False
    return state, journal, ["ERR SYNTAX unknown command " + tokens[0]], False


def main():
    state = domain.State()
    journal = Journal()
    for raw in sys.stdin:
        tokens, err = lexer.tokenize(raw)
        if tokens is None:
            continue
        state, journal, lines, stop = dispatch(state, journal, tokens)
        for line in lines:
            print(line)
        if stop:
            return 0
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
