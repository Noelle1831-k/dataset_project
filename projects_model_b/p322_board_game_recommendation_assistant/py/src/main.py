"""Command router and stdin-to-stdout protocol loop."""
import sys
import domain
import lexer
import metrics
import search
from domain import DomainError
from ops import OperationEngine


def format_error(error):
    code = error.code
    if code in ("DUP_KEY", "UNKNOWN_KEY", "MISSING", "BAD_TYPE"):
        return f"ERR {code} key={error.key}"
    if code in ("EXISTS", "NOT_FOUND"):
        return f"ERR {code} id={error.field}"
    if code == "BAD_ARG":
        return f"ERR BAD_ARG field={error.field}"
    if code == "RANGE":
        return f"ERR RANGE {error.field}"
    return f"ERR {code}"


def execute(command, args, engine, emit):
    if command in ("EXIT", "QUIT"):
        if args:
            raise lexer.LexError("SYNTAX")
        return True
    if command == "REGISTER":
        game = engine.register(args)
        emit(f"OK REGISTER id={game.id} total={engine.registry.total}")
    elif command == "UPDATE":
        game, changed = engine.update(args)
        emit(f"OK UPDATE id={game.id} changed={changed} total={engine.registry.total}")
    elif command == "REMOVE":
        game = engine.remove(args)
        emit(f"OK REMOVE id={game.id} total={engine.registry.total}")
    elif command == "PREF":
        emit(metrics.render_pref(engine.set_preferences(args)))
    elif command == "RECOMMEND":
        top = engine.recommend_top(args)
        rows = search.rank(engine.registry.all_games(), engine.pref, top)
        emit(f"OK RECOMMEND count={len(rows)}")
        for index, (game, value) in enumerate(rows, 1):
            emit(metrics.render_game(index, game, value))
    elif command == "ROLLBACK":
        steps, remaining, target = engine.rollback(args)
        profile = "set" if target.pref is not None else "none"
        emit(f"OK ROLLBACK steps={steps} history={remaining} total={engine.registry.total} pref={profile}")
    elif command == "STATS":
        if args:
            raise lexer.LexError("SYNTAX")
        emit(metrics.render_stats(engine.statistics()))
    else:
        emit(f"ERR UNKNOWN_COMMAND cmd={command}")
    return False


def main():
    engine = OperationEngine()
    for raw in sys.stdin:
        try:
            parsed = lexer.parse_line(raw)
            if parsed is None:
                continue
            if execute(parsed[0], parsed[1], engine, print):
                break
        except (lexer.LexError, DomainError) as error:
            print(format_error(error))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
