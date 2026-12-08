"""TaskTracker stdin/stdout command router."""
import sys

from journal import JournalLog
from lexer import command_word, split_tokens
from metrics import render_rank, render_report, render_task
from ops import OperationEngine
from registry import Registry
from search import filter_tasks, parse_filter, rank_tasks


def emit(result, output):
    """Print either an error code or a successful payload."""
    code, payload = result
    if code is None:
        output.write(payload + "\n")
    else:
        output.write("ERR " + code + "\n")


def handle_line(line, engine, registry, output):
    """Route one command; return True to terminate the loop."""
    tokens = split_tokens(line)
    if len(tokens) == 0:
        return False
    command = command_word(tokens)
    if command in ("EXIT", "QUIT"):
        return True
    if command == "REGISTER":
        emit(engine.register(tokens[1:]), output)
    elif command == "UPDATE":
        if len(tokens) < 3:
            output.write("ERR SYNTAX\n")
        else:
            emit(engine.update(tokens[1], tokens[2:]), output)
    elif command == "REMOVE":
        if len(tokens) != 2:
            output.write("ERR SYNTAX\n")
        else:
            emit(engine.remove(tokens[1]), output)
    elif command == "ROLLBACK":
        if len(tokens) != 2:
            output.write("ERR SYNTAX\n")
        else:
            from lexer import parse_uint
            amount, error = parse_uint(tokens[1], 1, 1000)
            if error is not None:
                output.write("ERR " + error + "\n")
            else:
                emit(engine.rollback(amount), output)
    elif command == "FILTER":
        criteria, error = parse_filter(tokens[1:])
        if error is not None:
            output.write("ERR " + error + "\n")
        else:
            selected = filter_tasks(registry.all_tasks(), criteria)
            output.write("OK FILTER {}\n".format(len(selected)))
            for task in selected:
                output.write(render_task(task) + "\n")
    elif command == "LEADERBOARD":
        if len(tokens) != 2:
            output.write("ERR SYNTAX\n")
        else:
            from lexer import parse_uint
            limit, error = parse_uint(tokens[1], 1, 100)
            if error is not None:
                output.write("ERR " + error + "\n")
            else:
                ranked = rank_tasks(registry.all_tasks(), limit)
                output.write("OK RANK {}\n".format(len(ranked)))
                for position, task in enumerate(ranked, 1):
                    output.write(render_rank(position, task) + "\n")
    elif command == "REPORT":
        if len(tokens) != 1:
            output.write("ERR SYNTAX\n")
        else:
            output.write(render_report(registry.all_tasks()) + "\n")
    else:
        output.write("ERR UNKNOWN\n")
    return False


def run_cli(input_stream=None, output_stream=None):
    """Run the protocol until EXIT, QUIT, or EOF."""
    source = input_stream if input_stream is not None else sys.stdin
    sink = output_stream if output_stream is not None else sys.stdout
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    while True:
        line = source.readline()
        if line == "":
            break
        if handle_line(line, engine, registry, sink):
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(run_cli())
