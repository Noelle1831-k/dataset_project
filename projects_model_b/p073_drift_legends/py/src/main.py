"""Table-oriented command router and stdin/stdout protocol loop."""
import sys
import lexer
import domain
import search
import metrics
from ops import OperationEngine


def dispatch(engine, command, tokens):
    """Handle one command and return (output lines, stop flag)."""
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "REGISTER":
        return engine.register(tokens), False
    if command == "UPDATE":
        return engine.update(tokens), False
    if command == "REMOVE":
        return engine.remove(tokens), False
    if command == "ROLLBACK":
        return engine.rollback(tokens), False
    if command == "FILTER":
        fields = lexer.parse_fields(tokens)
        error = lexer.require_fields(fields, ("car", "min_score"))
        if error:
            return ["ERR " + error], False
        car = fields["car"]
        minimum = lexer.parse_int(fields["min_score"], 0, 1000000)
        if minimum is None:
            return ["ERR BAD_ARG"], False
        if car != "all" and car not in domain.CAR_NAMES:
            return ["ERR BAD_ARG"], False
        rows = search.filter_runs(engine.repository.all_runs(), car, minimum)
        return metrics.render_filter(rows), False
    if command == "LEADERBOARD":
        fields = lexer.parse_fields(tokens)
        error = lexer.require_fields(fields, ("top",))
        if error:
            return ["ERR " + error], False
        top = lexer.parse_int(fields["top"], 1, 20)
        if top is None:
            return ["ERR BAD_ARG"], False
        rows = search.leaderboard(engine.repository.all_runs(), top)
        return metrics.render_board(rows), False
    if command == "REPORT":
        fields = lexer.parse_fields(tokens)
        error = lexer.require_fields(fields, ())
        if error:
            return ["ERR " + error], False
        stats = metrics.summarize(engine.repository.all_runs())
        return [metrics.render_report(stats)], False
    return ["ERR CMD"], False


def main():
    """Consume protocol lines until EOF or an explicit exit command."""
    engine = OperationEngine()
    for line in sys.stdin:
        command, tokens = lexer.split_line(line)
        if command is None:
            continue
        lines, stop = dispatch(engine, command, tokens)
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    main()
