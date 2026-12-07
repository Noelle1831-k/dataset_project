"""Command router and stdin/stdout protocol loop."""
import sys
import lexer
import search
import metrics
from domain import token_csv, valid_metric
from ops import OperationEngine

def fail(code):
    return ["ERR " + code], False

def handle(engine, line):
    parts = lexer.tokenize(line)
    if not parts:
        return [], False
    command = lexer.command_name(parts[0])
    if command in ("EXIT", "QUIT"):
        if len(parts) != 1:
            return fail("BAD_ARG")
        return [], True
    if command == "REGISTER":
        if len(parts) < 3 or not lexer.valid_name(parts[1], 16):
            return fail("BAD_ARG")
        output, error = engine.register(parts[1], parts[2:])
        return ([output], False) if error is None else fail(error)
    if command == "UPDATE":
        if len(parts) < 3 or not lexer.valid_name(parts[1], 16):
            return fail("BAD_ARG")
        output, error = engine.update(parts[1], parts[2:])
        return ([output], False) if error is None else fail(error)
    if command == "REMOVE":
        if len(parts) != 2 or not lexer.valid_name(parts[1], 16):
            return fail("BAD_ARG")
        output, error = engine.remove(parts[1])
        return ([output], False) if error is None else fail(error)
    if command == "INSPECT":
        if len(parts) != 2 or not lexer.valid_name(parts[1], 16):
            return fail("BAD_ARG")
        dataset = engine.registry.get(parts[1])
        if dataset is None:
            return fail("NOT_FOUND")
        return ["INSPECT {} n={}".format(dataset.name, dataset.size()),
                "TOKENS " + token_csv(dataset)], False
    if command == "COMPARE":
        if len(parts) != 4:
            return fail("BAD_ARG")
        metric = lexer.normalize_metric(parts[3])
        if metric is None:
            return fail("BAD_ARG")
        score = search.compare(engine.registry, parts[1], parts[2], metric)
        if score is None:
            return fail("NOT_FOUND")
        return ["COMPARE {} {} {} {}".format(parts[1], parts[2], metric, score)], False
    if command == "MATRIX":
        if len(parts) != 2:
            return fail("BAD_ARG")
        metric = lexer.normalize_metric(parts[1])
        if metric is None:
            return fail("BAD_ARG")
        ids, rows = search.matrix_rows(engine.registry, metric)
        lines = ["MATRIX {} n={}".format(metric, len(ids))]
        if not ids:
            lines.append("EMPTY")
        for name, scores in rows:
            lines.append(name + " " + " ".join(str(value) for value in scores))
        return lines, False
    if command == "LEADERBOARD":
        if len(parts) != 4:
            return fail("BAD_ARG")
        metric = lexer.normalize_metric(parts[2])
        limit = lexer.parse_uint(parts[3], 1, 32)
        if metric is None or limit is None:
            return fail("BAD_ARG")
        rows = search.leaderboard(engine.registry, parts[1], metric, limit)
        if rows is None:
            return fail("NOT_FOUND")
        lines = ["LEADERBOARD {} {} k={}".format(parts[1], metric, limit)]
        if not rows:
            lines.append("EMPTY")
        for rank in range(len(rows)):
            lines.append("{} {} {}".format(rank + 1, rows[rank][0], rows[rank][1]))
        return lines, False
    if command == "FILTER":
        if len(parts) != 5:
            return fail("BAD_ARG")
        metric = lexer.normalize_metric(parts[2])
        low = lexer.parse_uint(parts[3], 0, 10000)
        high = lexer.parse_uint(parts[4], 0, 10000)
        if metric is None or low is None or high is None or low > high:
            return fail("BAD_ARG")
        rows = search.filter_range(engine.registry, parts[1], metric, low, high)
        if rows is None:
            return fail("NOT_FOUND")
        stats = metrics.summarize([score for _, score in rows])
        lines = ["FILTER {} {} min={} max={} count={} mean={} median={} p90={} outliers={}".format(
            parts[1], metric, low, high, stats["count"], stats["mean"],
            stats["median"], stats["p90"], stats["outliers"])]
        if not rows:
            lines.append("EMPTY")
        for name, score in rows:
            lines.append("{} {}".format(name, score))
        return lines, False
    if command == "ROLLBACK":
        if len(parts) != 2:
            return fail("BAD_ARG")
        steps = lexer.parse_uint(parts[1], 0, 1000)
        if steps is None:
            return fail("BAD_ARG")
        output, error = engine.rollback(steps)
        return ([output], False) if error is None else fail(error)
    return fail("UNKNOWN")

def run():
    engine = OperationEngine()
    for raw in sys.stdin:
        lines, stop = handle(engine, raw)
        for line in lines:
            print(line)
        if stop:
            break

if __name__ == "__main__":
    run()
