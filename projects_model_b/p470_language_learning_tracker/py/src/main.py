"""Command router and deterministic stdin/stdout loop."""
import sys
import journal
import metrics
import ops
import registry
import search
from lexer import decode_options, is_id, is_name, split_line, to_int


def parse_register(tokens):
    """Validate REGISTER arguments before invoking stateful operations."""
    if len(tokens) != 4 or not is_id(tokens[1]) or not is_name(tokens[2]):
        return None
    target = to_int(tokens[3], 1, 10000)
    if target is None:
        return None
    return tokens[1], tokens[2], target


def execute(tokens, repo, log):
    """Execute one tokenized command and return lines plus stop flag."""
    command = tokens[0]
    if command == "REGISTER":
        parsed = parse_register(tokens)
        if parsed is None:
            return ["ERR BAD_ARG" if len(tokens) == 4 else "ERR SYNTAX"], False
        return ops.register(repo, log, *parsed), False
    if command == "LOG":
        if len(tokens) != 5:
            return ["ERR SYNTAX"], False
        learner_id = tokens[1]
        if not is_id(learner_id):
            return ["ERR BAD_ARG"], False
        minutes = to_int(tokens[2], 0, 1440)
        vocab = to_int(tokens[3], 0, 1000)
        grammar = to_int(tokens[4], 0, 1000)
        if minutes is None or vocab is None or grammar is None:
            return ["ERR BAD_ARG"], False
        return ops.log_session(repo, log, learner_id, minutes, vocab, grammar), False
    if command == "UPDATE":
        if len(tokens) != 4:
            return ["ERR SYNTAX"], False
        if not is_id(tokens[1]):
            return ["ERR BAD_ARG"], False
        return ops.update(repo, log, tokens[1], tokens[2], tokens[3]), False
    if command == "REMOVE":
        if len(tokens) != 2:
            return ["ERR SYNTAX"], False
        return ops.remove(repo, log, tokens[1]), False
    if command == "ROLLBACK":
        if len(tokens) != 2:
            return ["ERR SYNTAX"], False
        steps = to_int(tokens[1], 0, 1000)
        if steps is None:
            return ["ERR BAD_ARG"], False
        restored = log.replay(repo, steps)
        return ["OK ROLLBACK steps=%d restored=%d" % (steps, restored)], False
    if command == "REPORT":
        return route_report(tokens, repo), False
    if command == "LEADERBOARD":
        return route_leaderboard(tokens, repo), False
    return ["ERR SYNTAX"], False


def route_report(tokens, repo):
    """Route detail reports and filtered cohort reports."""
    if len(tokens) < 2:
        return ["ERR SYNTAX"]
    if tokens[1] == "ALL":
        options = decode_options(tokens[2:])
        query = search.build_query(options) if options is not None else None
        if query is None:
            return ["ERR BAD_ARG"]
        rows = search.select_rows(repo.values(), query)
        lines = [metrics.render_detail("ROW", row) for row in rows]
        return lines + [metrics.render_summary(metrics.calculate(rows))]
    if len(tokens) != 2 or not is_id(tokens[1]):
        return ["ERR SYNTAX"]
    learner = repo.get(tokens[1])
    if learner is None:
        return ["ERR NOT_FOUND"]
    return [metrics.render_detail("REPORT", learner)]


def route_leaderboard(tokens, repo):
    """Validate metric and limit, then rank learners."""
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    if tokens[1] not in ("minutes", "vocab", "grammar", "mastery"):
        return ["ERR BAD_ARG"]
    limit = to_int(tokens[2], 1, 100)
    if limit is None:
        return ["ERR BAD_ARG"]
    rows = search.leaderboard(repo.values(), tokens[1], limit)
    if not rows:
        return ["ERR EMPTY"]
    lines = []
    position = 1
    for row in rows:
        value = search.metric_value(row, tokens[1])
        lines.append(metrics.render_rank(position, row, tokens[1], value))
        position += 1
    return lines


def main():
    """Read commands until EOF or an explicit exit."""
    repo = registry.Repository()
    log = journal.JournalLog()
    for raw in sys.stdin:
        tokens = split_line(raw)
        if not tokens:
            continue
        if tokens[0] in ("EXIT", "QUIT") and len(tokens) == 1:
            break
        lines, stop = execute(tokens, repo, log)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
