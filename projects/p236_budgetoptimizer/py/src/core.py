"""Stateful engine: command dispatch, validation, undo ledger."""

from models import Entry, LedgerAction, MAX_CENTS, to_cents, valid_cat, valid_id, fmt2, pct
import algo


ERR_SYNTAX = 'ERR SYNTAX'
ERR_ARGS = 'ERR ARGS'
ERR_DUP = 'ERR DUP'
ERR_DOMAIN = 'ERR DOMAIN'
ERR_MISSING = 'ERR MISSING'

COMMANDS = ('INCOME', 'EXPENSE', 'DEL', 'SETGOAL', 'LIST', 'REPORT', 'OPTIMIZE', 'SUGGEST', 'UNDO', 'STATS')

MIN_ARGC = {'INCOME': 3, 'EXPENSE': 4, 'DEL': 2, 'SETGOAL': 3, 'OPTIMIZE': 2, 'SUGGEST': 2}


class Engine(object):
    def __init__(self):
        self.entries = {}
        self.goals = {}
        self.ledger = []
        self.calls = 0

    def run(self, line):
        self.calls += 1
        toks = line.strip().split()
        if not toks:
            return None
        cmd = toks[0]
        if cmd not in COMMANDS:
            return ERR_SYNTAX
        if cmd in MIN_ARGC and len(toks) != MIN_ARGC[cmd]:
            return ERR_ARGS
        if cmd not in MIN_ARGC and len(toks) > 2:
            return ERR_ARGS
        if cmd == 'INCOME':
            return self.do_income(toks)
        elif cmd == 'EXPENSE':
            return self.do_expense(toks)
        elif cmd == 'DEL':
            return self.do_del(toks)
        elif cmd == 'SETGOAL':
            return self.do_setgoal(toks)
        elif cmd == 'LIST':
            return self.do_list(toks)
        elif cmd == 'REPORT':
            return self.do_report(toks)
        elif cmd == 'OPTIMIZE':
            return self.do_optimize(toks)
        elif cmd == 'SUGGEST':
            return self.do_suggest(toks)
        elif cmd == 'UNDO':
            return self.do_undo(toks)
        return self.do_stats(toks)

    def push(self, op, payload):
        self.ledger.append(LedgerAction(op, payload))

    def expenses(self):
        return [e for e in self.entries.values() if e.kind == 'OUT']

    def incomes(self):
        return [e for e in self.entries.values() if e.kind == 'IN']

    def do_income(self, toks):
        ident = toks[1]
        if not valid_id(ident):
            return ERR_DOMAIN
        cents = to_cents(toks[2])
        if cents is None:
            return ERR_SYNTAX
        if cents < 0 or cents > MAX_CENTS:
            return ERR_DOMAIN
        if ident in self.entries:
            return ERR_DUP
        self.entries[ident] = Entry(ident, 'IN', '-', cents)
        self.push('INCOME', (ident,))
        return 'OK INCOME ' + ident

    def do_expense(self, toks):
        ident = toks[1]
        cat = toks[2]
        if not valid_id(ident) or not valid_cat(cat):
            return ERR_DOMAIN
        cents = to_cents(toks[3])
        if cents is None:
            return ERR_SYNTAX
        if cents <= 0 or cents > MAX_CENTS:
            return ERR_DOMAIN
        if ident in self.entries:
            return ERR_DUP
        self.entries[ident] = Entry(ident, 'OUT', cat, cents)
        self.push('EXPENSE', (ident,))
        return 'OK EXPENSE ' + ident

    def do_del(self, toks):
        ident = toks[1]
        if ident not in self.entries:
            return ERR_MISSING
        old = self.entries.pop(ident)
        self.push('DEL', (old))
        return 'OK DEL ' + ident

    def do_setgoal(self, toks):
        cat = toks[1]
        if not valid_cat(cat):
            return ERR_DOMAIN
        cents = to_cents(toks[2])
        if cents is None:
            return ERR_SYNTAX
        if cents <= 0 or cents > MAX_CENTS:
            return ERR_DOMAIN
        prev = self.goals.get(cat)
        self.goals[cat] = cents
        self.push('GOAL', (cat, prev))
        return 'OK GOAL %s %d' % (cat, cents)

    def do_list(self, toks):
        if len(toks) == 2:
            if not valid_cat(toks[1]):
                return ERR_DOMAIN
            pool = [e for e in self.entries.values() if e.cat == toks[1]]
        else:
            pool = list(self.entries.values())
        pool.sort(key=lambda e: e.sortkey())
        total = 0
        for e in pool:
            total += e.cents
        out = ['LIST %d %d' % (len(pool), total)]
        for e in pool:
            out.append('%s %s %s %d' % (e.id, e.kind, e.cat, e.cents))
        return '\n'.join(out)

    def do_report(self, toks):
        spans = algo.aggregate(self.expenses(), lambda e: e.cat, 'OUT')
        keys = sorted(spans.keys(), key=lambda c: (-spans[c], c))
        out = []
        for cat in keys:
            spent = spans[cat]
            goal = self.goals.get(cat, 0)
            if goal > 0:
                ratio = pct(spent, goal)
                if spent > goal:
                    status = 'OVER'
                elif spent == goal:
                    status = 'MET'
                else:
                    status = 'UNDER'
            else:
                ratio = '-'
                status = 'NONE'
            out.append('R %s %d %d %s %s' % (cat, spent, goal, ratio, status))
        inc = sum(e.cents for e in self.incomes())
        spent = sum(e.cents for e in self.expenses())
        bal = inc - spent
        rate = pct(bal, inc)
        out.append('BAL %d %d %d %s' % (inc, spent, bal, rate))
        return '\n'.join(out)

    def do_optimize(self, toks):
        target = to_cents(toks[1])
        if target is None:
            return ERR_SYNTAX
        if target <= 0:
            return ERR_DOMAIN
        chosen, acc = algo.greedy_cut(self.expenses(), target)
        total = 0
        for e in self.expenses():
            total += e.cents
        if chosen is None:
            return 'OPT IMPOSSIBLE %d' % acc
        out = ['OPT %d %d %d' % (len(chosen), acc, total - acc)]
        for e in chosen:
            out.append('%s %s %d' % (e.id, e.cat, e.cents))
        return '\n'.join(out)

    def do_suggest(self, toks):
        n = to_cents(toks[1])
        if n is None:
            return ERR_SYNTAX
        if n <= 0:
            return ERR_DOMAIN
        spans = algo.aggregate(self.expenses(), lambda e: e.cat, 'OUT')
        total = sum(spans.values())
        items = algo.top_categories(spans, n)
        out = ['SUG %d' % len(items)]
        for cat, spent in items:
            out.append('%s %d %s' % (cat, spent, pct(spent, total)))
        return '\n'.join(out)

    def do_undo(self, toks):
        if not self.ledger:
            return 'ERR UNDO_EMPTY'
        act = self.ledger.pop()
        if act.op == 'INCOME' or act.op == 'EXPENSE':
            self.entries.pop(act.payload[0], None)
        elif act.op == 'DEL':
            old = act.payload
            self.entries[old.id] = old
        elif act.op == 'GOAL':
            cat, prev = act.payload
            if prev is None:
                self.goals.pop(cat, None)
            else:
                self.goals[cat] = prev
        return 'OK UNDO ' + act.op

    def do_stats(self, toks):
        allr = list(self.entries.values())
        mn, mx, avg = algo.balance_stats(allr)
        cats = len(set(e.cat for e in self.expenses()))
        return 'STATS inc=%d exp=%d cats=%d goals=%d ledger=%d max=%d min=%d avg=%s' % (
            len(self.incomes()), len(self.expenses()), cats, len(self.goals),
            len(self.ledger), mx, mn, fmt2(avg))
