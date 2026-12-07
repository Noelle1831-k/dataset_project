"""stdin/stdout command router for the password vault."""

import sys

from analytics import stats_report
from history import History, rollback
from mutations import add_account, delete_account, update_account
from parser import is_token, parse_int, split_fields
from query import list_accounts, show_account
from ranking import rank_report
from store import Vault

MAX_ID = 1000000


def dispatch(tokens, vault, history):
    command = tokens[0]
    if command == "ADD":
        return add_account(vault, history, tokens)
    if command == "UPDATE":
        return update_account(vault, history, tokens)
    if command == "DEL":
        return delete_account(vault, history, tokens)
    if command == "SHOW":
        if len(tokens) != 2:
            return "ERR SYNTAX"
        ident = parse_int(tokens[1], 1, MAX_ID)
        if ident is None:
            return "ERR ARG"
        return show_account(vault, ident)
    if command == "LIST":
        return list_command(vault, tokens)
    if command == "RANK":
        return rank_report(vault, tokens)
    if command == "STATS":
        return stats_report(vault) if len(tokens) == 1 else "ERR SYNTAX"
    if command == "UNDO":
        return rollback(vault, history, tokens)
    return "ERR UNKNOWN"


def list_command(vault, tokens):
    if len(tokens) > 3:
        return "ERR SYNTAX"
    min_score = 0
    prefix = None
    if len(tokens) >= 2:
        min_score = parse_int(tokens[1], 0, 100)
        if min_score is None:
            return "ERR ARG"
    if len(tokens) == 3:
        prefix = tokens[2] if is_token(tokens[2]) else None
        if prefix is None:
            return "ERR ARG"
    return list_accounts(vault, min_score, prefix)


def emit(result):
    if isinstance(result, list):
        for line in result:
            print(line)
    else:
        print(result)


def main():
    vault = Vault()
    history = History()
    for raw_line in sys.stdin:
        tokens = split_fields(raw_line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        emit(dispatch(tokens, vault, history))
    return 0


if __name__ == "__main__":
    main()
