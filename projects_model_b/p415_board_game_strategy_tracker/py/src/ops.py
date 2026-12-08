"""Stateful command operations and policy enforcement."""
from lexer import (LexError, parse_action, parse_archetype, parse_filter_args,
                   parse_ident, parse_int)
from domain import apply_move, create_strategy, grade
import metrics
import search


class OpError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


def handle_init(registry, log, args):
    if len(args) != 4:
        raise OpError("SYNTAX")
    ident = parse_ident(args[0])
    archetype = parse_archetype(args[1])
    risk = parse_int(args[2], 0, 100)
    focus = parse_int(args[3], 0, 100)
    if registry.has(ident):
        raise OpError("EXISTS")
    strategy = create_strategy(ident, archetype, risk, focus)
    registry.add(strategy)
    log.reset(ident, strategy.snapshot())
    return [f"OK INIT {ident} archetype={archetype} risk={risk} focus={focus}"]


def handle_move(registry, log, args):
    if len(args) != 4:
        raise OpError("SYNTAX")
    ident = parse_ident(args[0])
    action = parse_action(args[1])
    tile = parse_int(args[2], 0, 63)
    value = parse_int(args[3], 0, 50)
    strategy = registry.get(ident)
    if strategy is None:
        raise OpError("NOTFOUND")
    apply_move(strategy, action, tile, value)
    log.record(ident, strategy.snapshot())
    return [f"OK MOVE {ident} turn={strategy.moves} score={strategy.score} "
            f"risk={strategy.risk} focus={strategy.focus}"]


def handle_undo(registry, log, args):
    if len(args) != 2:
        raise OpError("SYNTAX")
    ident = parse_ident(args[0])
    count = parse_int(args[1], 1, 10000)
    strategy = registry.get(ident)
    if strategy is None:
        raise OpError("NOTFOUND")
    if strategy.moves == 0:
        raise OpError("EMPTY")
    if count > strategy.moves:
        raise OpError("RANGE")
    strategy.restore(log.undo(ident, count))
    return [f"OK UNDO {ident} removed={count} moves={strategy.moves} score={strategy.score}"]


def handle_eval(registry, args):
    if len(args) != 1:
        raise OpError("SYNTAX")
    strategy = registry.get(parse_ident(args[0]))
    if strategy is None:
        raise OpError("NOTFOUND")
    return [f"EVAL {strategy.ident} archetype={strategy.archetype} moves={strategy.moves} "
            f"score={strategy.score} risk={strategy.risk} focus={strategy.focus} "
            f"grade={grade(strategy.score)}"]


def handle_filter(registry, args):
    spec = parse_filter_args(args)
    rows = search.filter_strategies(registry.values(), spec)
    lines = [f"FILTER count={len(rows)}"]
    for strategy in rows:
        lines.append(f"ROW id={strategy.ident} archetype={strategy.archetype} "
                     f"score={strategy.score} moves={strategy.moves}")
    return lines


def handle_report(registry, args):
    if args:
        raise OpError("SYNTAX")
    return metrics.render_report(registry)
