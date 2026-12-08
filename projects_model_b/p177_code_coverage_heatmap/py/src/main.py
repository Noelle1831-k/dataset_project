"""Command router and stdin-to-stdout protocol loop."""
import sys

import journal
import lexer
import metrics
import ops
import registry
import search


def handle_filter(args, repository):
    """Validate a range and render the filtered heatmap rows."""
    if len(args) != 2:
        return ["ERR SYNTAX"]
    minimum = lexer.parse_uint(args[0], 0, 10000)
    maximum = lexer.parse_uint(args[1], 0, 10000)
    if minimum is None or maximum is None or minimum > maximum:
        return ["ERR RANGE"]
    return search.format_filter(search.filter_records(repository.all_records(), minimum, maximum))


def handle_leaderboard(args, repository):
    """Validate K and render the lowest-coverage ranking."""
    if len(args) != 1:
        return ["ERR SYNTAX"]
    k = lexer.parse_uint(args[0], 1, 1000)
    if k is None:
        return ["ERR RANGE"]
    if repository.count() == 0:
        return ["ERR EMPTY"]
    return search.format_leaderboard(search.top_k(repository.all_records(), k))


def handle_report(args, repository, calculator):
    """Validate REPORT arity and format aggregate metrics."""
    if args:
        return ["ERR SYNTAX"]
    return [metrics.report_line(calculator.summarize(repository.all_records()))]


def route(tokens, repository, engine, calculator):
    """Dispatch one tokenized line and return output lines plus stop flag."""
    command = lexer.command_of(tokens)
    args = tokens[1:]
    if command == "REGISTER":
        return engine.register(args), False
    if command == "UPDATE":
        return engine.update(args), False
    if command == "REMOVE":
        return engine.remove(args), False
    if command == "ROLLBACK":
        return engine.rollback(args), False
    if command == "FILTER":
        return handle_filter(args, repository), False
    if command == "LEADERBOARD":
        return handle_leaderboard(args, repository), False
    if command == "REPORT":
        return handle_report(args, repository, calculator), False
    if command == "EXIT" or command == "QUIT":
        if args:
            return ["ERR SYNTAX"], False
        return [], True
    return ["ERR CMD"], False


def main():
    """Consume protocol lines until EOF or an explicit exit command."""
    repository = registry.Repository()
    history = journal.JournalLog()
    engine = ops.OperationEngine(repository, history)
    calculator = metrics.MetricsCalculator()
    for raw_line in sys.stdin:
        tokens = lexer.tokenize(raw_line)
        if not tokens:
            continue
        lines, stop = route(tokens, repository, engine, calculator)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
