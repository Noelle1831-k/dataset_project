"""BudgetOptimizer CLI router and stdin-to-stdout execution loop."""

import sys
import analytics
import history
import mutations
import parser
import query
import ranking
from store import Store


class Engine(object):
    """One isolated budgeting session."""

    def __init__(self):
        self.state = Store()

    def run(self, line):
        toks = parser.tokenize(line)
        if not toks:
            return None
        cmd = toks[0]
        if cmd not in parser.COMMANDS:
            return parser.ERR_SYNTAX
        err = parser.arity_error(cmd, toks)
        if err is not None:
            return err
        if cmd == "INCOME":
            return mutations.do_income(self.state, toks)
        elif cmd == "EXPENSE":
            return mutations.do_expense(self.state, toks)
        elif cmd == "DEL":
            return mutations.do_del(self.state, toks)
        elif cmd == "SETGOAL":
            return mutations.do_setgoal(self.state, toks)
        elif cmd == "LIST":
            return query.do_list(self.state, toks)
        elif cmd == "REPORT":
            return analytics.report(self.state)
        elif cmd == "OPTIMIZE":
            return self.do_optimize(toks)
        elif cmd == "SUGGEST":
            return analytics.suggest(self.state, toks)
        elif cmd == "UNDO":
            return history.undo(self.state)
        return analytics.stats(self.state)

    def do_optimize(self, toks):
        target = parser.to_cents(toks[1])
        if target is None:
            return parser.ERR_SYNTAX
        if target <= 0:
            return parser.ERR_DOMAIN
        expenses = self.state.expenses()
        chosen, acc = ranking.greedy_cut(expenses, target)
        total = self.state.expense_total()
        if chosen is None:
            return "OPT IMPOSSIBLE %d" % acc
        out = ["OPT %d %d %d" % (len(chosen), acc, total - acc)]
        for entry in chosen:
            out.append("%s %s %d" % (entry.id, entry.cat, entry.cents))
        return "\n".join(out)


def main():
    eng = Engine()
    buf = sys.stdin.read()
    for raw in buf.split("\n"):
        line = raw.strip()
        if not line:
            continue
        toks = line.split()
        if toks[0] == "QUIT":
            break
        result = eng.run(line)
        if result is not None:
            print(result)


if __name__ == "__main__":
    main()
