import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from parser import tokenize
from store import Store
from history import History
from mutations import add_document, delete_document, update_document
from query import list_documents
from ranking import top_documents
from analytics import stats_documents


def dispatch(tokens, store, history):
    command = tokens[0]
    args = tokens[1:]
    if command == "ADD":
        return add_document(store, history, args)
    if command == "UPDATE":
        return update_document(store, history, args)
    if command == "DELETE":
        return delete_document(store, history, args)
    if command == "UNDO":
        if len(args) != 0:
            return "ERR SYNTAX"
        return history.undo(store)
    if command == "LIST":
        return list_documents(store, args)
    if command == "TOP":
        return top_documents(store, args)
    if command == "STATS":
        return stats_documents(store, args)
    return "ERR CMD"


def run():
    store = Store()
    history = History()
    for raw in sys.stdin:
        line = raw.strip()
        if line == "":
            continue
        if line == "QUIT":
            break
        tokens = tokenize(line)
        try:
            result = dispatch(tokens, store, history)
        except Exception:
            result = "ERR ARG"
        if isinstance(result, list):
            print("\n".join(result))
        else:
            print(result)
    return 0


if __name__ == "__main__":
    sys.exit(run())
