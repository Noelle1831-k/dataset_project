"""GraphicBuilder stdin/stdout command router."""
import sys
import domain
import lexer
import metrics
import ops
import search


def emit_error(code):
    print("ERR " + code)


def execute(engine, name, args):
    """Execute one decoded command; return False to stop the loop."""
    if name in ("EXIT", "QUIT"):
        return False
    if name == "DEFINE":
        shape_id = lexer.parse_int(args[0])
        width = lexer.parse_int(args[2])
        height = lexer.parse_int(args[3])
        fill = lexer.parse_int(args[4])
        if None in (shape_id, width, height, fill):
            emit_error("SYNTAX")
            return True
        ok, message = engine.define(shape_id, args[1], width, height, fill)
        print(message if ok else "ERR " + message)
        return True
    if name == "UPDATE":
        shape_id = lexer.parse_int(args[0])
        value = lexer.parse_int(args[2])
        if shape_id is None or value is None:
            emit_error("SYNTAX")
            return True
        ok, message = engine.update(shape_id, args[1], value)
        print(message if ok else "ERR " + message)
        return True
    if name == "REMOVE":
        shape_id = lexer.parse_int(args[0])
        if shape_id is None:
            emit_error("SYNTAX")
        else:
            ok, message = engine.remove(shape_id)
            print(message if ok else "ERR " + message)
        return True
    if name == "ROLLBACK":
        steps = 1 if len(args) == 0 else lexer.parse_int(args[0])
        if steps is None:
            emit_error("SYNTAX")
        else:
            ok, message = engine.rollback(steps)
            print(message if ok else "ERR " + message)
        return True
    if name == "FILTER":
        if not domain.validate_kind(args[0]):
            emit_error("ARG")
            return True
        limit = 512 if len(args) == 1 else lexer.parse_int(args[1])
        if limit is None or limit < 1 or limit > 512:
            emit_error("SYNTAX" if limit is None else "ARG")
            return True
        total, lines = search.filter_by_kind(engine.repo, args[0], limit)
        print("COUNT %d" % total)
        for line in lines:
            print(line)
        return True
    if name == "LEADERBOARD":
        count = lexer.parse_int(args[0])
        if count is None or count < 1 or count > 512:
            emit_error("SYNTAX" if count is None else "ARG")
            return True
        selected, lines = search.leaderboard(engine.repo, count)
        print("TOP %d" % selected)
        for line in lines:
            print(line)
        return True
    if name == "REPORT":
        print(metrics.report_line(engine.repo))
        return True
    if name == "INSPECT":
        shape_id = lexer.parse_int(args[0])
        if shape_id is None:
            emit_error("SYNTAX")
        elif engine.repo.find(shape_id) is None:
            emit_error("NOT_FOUND")
        else:
            print(domain.shape_line(engine.repo.find(shape_id)))
        return True
    emit_error("UNKNOWN_CMD")
    return True


def main():
    engine = ops.OperationEngine()
    for line in sys.stdin:
        decoded = lexer.decode(line)
        if decoded is None:
            emit_error("SYNTAX")
            continue
        name, args = decoded
        if not name:
            continue
        if execute(engine, name, args) is False:
            return 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
