"""Command router and stdin/stdout execution loop."""

import sys

import analytics
import mutations
import parser
import query
import ranking
from history import History
from store import Store

MAX_AMOUNT = 100000000


def handle(store, history, tokens):
    command = tokens[0]
    if command == "ADD":
        if len(tokens) != 5:
            return ["ERR ARG"]
        expense_id = tokens[1]
        category = tokens[2]
        if not parser.token_ok(expense_id) or not parser.token_ok(category):
            return ["ERR SYNTAX"]
        amount = parser.as_int(tokens[3])
        day = parser.as_int(tokens[4])
        if amount is None or day is None:
            return ["ERR SYNTAX"]
        if not parser.in_range(amount, 0, MAX_AMOUNT) or not parser.in_range(day, 1, 366):
            return ["ERR RANGE"]
        error = mutations.add_expense(store, history, expense_id, category, amount, day)
        if error is not None:
            return ["ERR " + error]
        return ["OK %d" % store.count()]
    if command == "UPD":
        if len(tokens) != 4:
            return ["ERR ARG"]
        expense_id = tokens[1]
        category = tokens[3]
        if not parser.token_ok(expense_id) or not parser.token_ok(category):
            return ["ERR SYNTAX"]
        amount = parser.as_int(tokens[2])
        if amount is None:
            return ["ERR SYNTAX"]
        if not parser.in_range(amount, 0, MAX_AMOUNT):
            return ["ERR RANGE"]
        error = mutations.update_expense(store, history, expense_id, amount, category)
        if error is not None:
            return ["ERR " + error]
        return ["OK %d" % store.count()]
    if command == "DEL":
        if len(tokens) != 2:
            return ["ERR ARG"]
        if not parser.token_ok(tokens[1]):
            return ["ERR SYNTAX"]
        error = mutations.delete_expense(store, history, tokens[1])
        if error is not None:
            return ["ERR " + error]
        return ["OK %d" % store.count()]
    if command == "BUDGET":
        if len(tokens) != 3:
            return ["ERR ARG"]
        category = tokens[1]
        if not parser.token_ok(category):
            return ["ERR SYNTAX"]
        limit = parser.as_int(tokens[2])
        if limit is None:
            return ["ERR SYNTAX"]
        if not parser.in_range(limit, 0, MAX_AMOUNT):
            return ["ERR RANGE"]
        error = mutations.set_budget(store, history, category, limit)
        if error is not None:
            return ["ERR " + error]
        return ["OK BUDGET %s %d" % (category, limit)]
    if command == "TOP":
        if len(tokens) != 2:
            return ["ERR ARG"]
        k = parser.as_int(tokens[1])
        if k is None:
            return ["ERR SYNTAX"]
        if not parser.in_range(k, 1, ranking.MAX_TOP):
            return ["ERR RANGE"]
        items = ranking.top_expenses(store, k)
        lines = ["TOPLIST %d" % len(items)]
        index = 1
        for item in items:
            lines.append(
                "TOP %d %s %d %s %d"
                % (index, item["id"], item["amount"], item["cat"], item["day"])
            )
            index += 1
        return lines
    if command == "RANGE":
        if len(tokens) != 3:
            return ["ERR ARG"]
        low = parser.as_int(tokens[1])
        high = parser.as_int(tokens[2])
        if low is None or high is None:
            return ["ERR SYNTAX"]
        if not parser.in_range(low, 0, 366) or not parser.in_range(high, 0, 366):
            return ["ERR RANGE"]
        if low > high:
            return ["ERR RANGE"]
        items = query.range_scan(store, low, high)
        lines = ["RANGE %d" % len(items)]
        for item in items:
            lines.append("ROW %s %s %d %d" % (item["id"], item["cat"], item["amount"], item["day"]))
        return lines
    if command == "REPORT":
        if len(tokens) != 2:
            return ["ERR ARG"]
        if not parser.token_ok(tokens[1]):
            return ["ERR SYNTAX"]
        report = analytics.category_report(store, tokens[1])
        return [analytics.format_report(tokens[1], report)]
    if command == "STATS":
        if len(tokens) != 1:
            return ["ERR ARG"]
        return [analytics.overall_stats(store)]
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG"]
        kind = mutations.undo(store, history)
        if kind is None:
            return ["ERR EMPTY_HISTORY"]
        return ["OK UNDO " + kind]
    return ["ERR UNKNOWN"]


def run():
    store = Store()
    history = History()
    for line in sys.stdin:
        tokens = parser.parse_line(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        for output in handle(store, history, tokens):
            print(output)


def main():
    run()


if __name__ == "__main__":
    main()
