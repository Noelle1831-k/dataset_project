"""Command router and stdin-to-stdout protocol loop."""

import sys

import domain
import journal
import lexer
import metrics
import ops
import registry
import search


def handle_filter(store, tokens):
    """Validate FILTER options and emit matching scene rows."""
    fields = lexer.parse_fields(tokens)
    if fields is None:
        return ["ERR SYNTAX"]
    allowed = {"min_score", "max_score", "label", "sort", "order"}
    if not lexer.no_extra_fields(fields, allowed):
        return ["ERR ARG"]
    low = lexer.parse_bounded(fields.get("min_score", "0"), domain.MIN_SCORE, domain.MAX_SCORE)
    high = lexer.parse_bounded(fields.get("max_score", "10000"), domain.MIN_SCORE, domain.MAX_SCORE)
    if low is None or high is None:
        return ["ERR ARG"]
    if low > high:
        return ["ERR RANGE"]
    label = fields.get("label")
    if label is not None and not lexer.valid_ident(label, 24):
        return ["ERR ARG"]
    mode = fields.get("sort", "start")
    order = fields.get("order", "asc")
    if mode not in {"score", "start", "id"} or order not in {"asc", "desc"}:
        return ["ERR ARG"]
    selected = search.filter_scenes(store.list_all(), low, high, label, mode, order)
    lines = ["FILTER count={}".format(len(selected))]
    for scene in selected:
        lines.append(metrics.render_scene("SCENE", scene))
    return lines


def handle_leaderboard(store, tokens):
    """Validate top-K arguments and emit ranked rows."""
    fields = lexer.parse_fields(tokens)
    if fields is None:
        return ["ERR SYNTAX"]
    if set(fields) != {"k"}:
        return ["ERR ARG"]
    limit = lexer.parse_bounded(fields["k"], 1, 1000)
    if limit is None:
        return ["ERR ARG"]
    selected = search.leaderboard(store.list_all(), limit)
    lines = ["LEADERBOARD count={}".format(len(selected))]
    for index, scene in enumerate(selected, start=1):
        lines.append("RANK rank={} id={} score={} dur={} label={}".format(
            index, scene.ident, scene.score, scene.duration, scene.label
        ))
    return lines


def handle_line(store, engine, raw, stop):
    """Route one raw line to a query or stateful operation."""
    tokens = lexer.tokenize_line(raw)
    if not tokens:
        return [], stop
    command = tokens[0].upper()
    if command in {"EXIT", "QUIT"}:
        return [], True
    if command == "FILTER":
        return handle_filter(store, tokens[1:]), stop
    if command == "LEADERBOARD":
        return handle_leaderboard(store, tokens[1:]), stop
    if command == "REPORT":
        if tokens[1:]:
            return ["ERR ARG"], stop
        stats = metrics.MetricsCalculator(store.list_all()).summarize()
        return [metrics.render_report(stats)], stop
    if command in ops.OperationEngine.MUTATIONS:
        valid, line = engine.handle(command, tokens[1:])
        return [line], stop
    return ["ERR CMD"], stop


def main():
    """Read the protocol until EOF or an explicit exit command."""
    store = registry.Registry()
    log = journal.JournalLog()
    engine = ops.OperationEngine(store, log)
    stop = False
    for raw in sys.stdin:
        lines, stop = handle_line(store, engine, raw, stop)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
