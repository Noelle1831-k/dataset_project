import sys

from parser import ParseError, split_line
from store import get_environment
from mutations import handle_env_create, handle_env_delete, handle_env_show
from mutations import handle_body, handle_step
from history import handle_undo
from query import handle_query
from ranking import handle_rank
from analytics import handle_stats


def dispatch(tokens, environments):
    verb = tokens[0]
    if verb == "ENV":
        if len(tokens) < 2:
            raise ParseError("SYNTAX")
        action = tokens[1]
        if action == "CREATE":
            return handle_env_create(tokens[2:], environments)
        if action == "DELETE":
            return handle_env_delete(tokens[2:], environments)
        if action == "SHOW":
            return handle_env_show(tokens[2:], environments)
        raise ParseError("UNKNOWN")
    if verb == "BODY":
        if len(tokens) < 2:
            raise ParseError("SYNTAX")
        return handle_body(tokens[2:], environments, tokens[1])
    if verb == "STEP":
        return handle_step(tokens[1:], environments)
    if verb == "QUERY":
        if len(tokens) < 2:
            raise ParseError("SYNTAX")
        return handle_query(tokens[2:], environments, tokens[1])
    if verb == "RANK":
        return handle_rank(tokens[1:], environments)
    if verb == "STATS":
        return handle_stats(tokens[1:], environments)
    if verb == "UNDO":
        return handle_undo(tokens[1:], environments)
    raise ParseError("UNKNOWN")


def emit(result):
    if isinstance(result, list):
        for line in result:
            print(line)
    else:
        print(result)


def main():
    environments = {}
    for raw_line in sys.stdin:
        tokens = split_line(raw_line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        try:
            result = dispatch(tokens, environments)
            emit(result)
        except ParseError as error:
            print("ERR " + error.code)


if __name__ == "__main__":
    main()
