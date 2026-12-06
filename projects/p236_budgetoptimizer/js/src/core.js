"use strict";
// Stateful engine implementing the BudgetOptimizer line protocol.

const parser = require("./parser");
const algo = require("./algo");

const ERR_SYNTAX = "ERR SYNTAX";
const ERR_ARGS = "ERR ARGS";
const ERR_DUP = "ERR DUP";
const ERR_DOMAIN = "ERR DOMAIN";
const ERR_MISSING = "ERR MISSING";

const COMMANDS = ["INCOME", "EXPENSE", "DEL", "SETGOAL", "LIST", "REPORT", "OPTIMIZE", "SUGGEST", "UNDO", "STATS"];
const ARITY = { INCOME: 3, EXPENSE: 4, DEL: 2, SETGOAL: 3, OPTIMIZE: 2, SUGGEST: 2 };

class Engine {
    constructor() {
        this.entries = {};
        this.goals = {};
        this.ledger = [];
    }

    run(line) {
        const toks = parser.tokenize(line);
        if (toks.length === 0) {
            return null;
        }
        const cmd = toks[0];
        if (!COMMANDS.includes(cmd)) {
            return ERR_SYNTAX;
        }
        if (ARITY[cmd] !== undefined) {
            if (toks.length !== ARITY[cmd]) {
                return ERR_ARGS;
            }
        } else if (toks.length > 2) {
            return ERR_ARGS;
        }
        if (cmd === "INCOME") {
            return this.doIncome(toks);
        } else if (cmd === "EXPENSE") {
            return this.doExpense(toks);
        } else if (cmd === "DEL") {
            return this.doDel(toks);
        } else if (cmd === "SETGOAL") {
            return this.doSetGoal(toks);
        } else if (cmd === "LIST") {
            return this.doList(toks);
        } else if (cmd === "REPORT") {
            return this.doReport();
        } else if (cmd === "OPTIMIZE") {
            return this.doOptimize(toks);
        } else if (cmd === "SUGGEST") {
            return this.doSuggest(toks);
        } else if (cmd === "UNDO") {
            return this.doUndo();
        }
        return this.doStats();
    }

    push(op, payload) {
        this.ledger.push({ op, payload });
    }

    expenses() {
        const out = [];
        for (const key of Object.keys(this.entries)) {
            const e = this.entries[key];
            if (e.kind === "OUT") {
                out.push(e);
            }
        }
        return out;
    }

    incomes() {
        const out = [];
        const keys = Object.keys(this.entries);
        for (let i = 0; i < keys.length; i++) {
            const e = this.entries[keys[i]];
            if (e.kind === "IN") {
                out.push(e);
            }
        }
        return out;
    }

    doIncome(toks) {
        const ident = toks[1];
        if (!parser.validId(ident)) {
            return ERR_DOMAIN;
        }
        const cents = parser.toCents(toks[2]);
        if (cents === undefined) {
            return ERR_SYNTAX;
        }
        if (cents < 0 || cents > parser.MAX_CENTS) {
            return ERR_DOMAIN;
        }
        if (this.entries[ident] !== undefined) {
            return ERR_DUP;
        }
        this.entries[ident] = { id: ident, kind: "IN", cat: "-", cents };
        this.push("INCOME", [ident]);
        return "OK INCOME " + ident;
    }

    doExpense(toks) {
        const ident = toks[1];
        const cat = toks[2];
        if (!parser.validId(ident) || !parser.validCat(cat)) {
            return ERR_DOMAIN;
        }
        const cents = parser.toCents(toks[3]);
        if (cents === undefined) {
            return ERR_SYNTAX;
        }
        if (cents <= 0 || cents > parser.MAX_CENTS) {
            return ERR_DOMAIN;
        }
        if (this.entries[ident] !== undefined) {
            return ERR_DUP;
        }
        this.entries[ident] = { id: ident, kind: "OUT", cat, cents };
        this.push("EXPENSE", [ident]);
        return "OK EXPENSE " + ident;
    }

    doDel(toks) {
        const ident = toks[1];
        if (this.entries[ident] === undefined) {
            return ERR_MISSING;
        }
        const old = this.entries[ident];
        delete this.entries[ident];
        this.push("DEL", old);
        return "OK DEL " + ident;
    }

    doSetGoal(toks) {
        const cat = toks[1];
        if (!parser.validCat(cat)) {
            return ERR_DOMAIN;
        }
        const cents = parser.toCents(toks[2]);
        if (cents === undefined) {
            return ERR_SYNTAX;
        }
        if (cents <= 0 || cents > parser.MAX_CENTS) {
            return ERR_DOMAIN;
        }
        const prev = this.goals[cat] === undefined ? null : this.goals[cat];
        this.goals[cat] = cents;
        this.push("GOAL", [cat, prev]);
        return "OK GOAL " + cat + " " + cents.toString();
    }

    doList(toks) {
        let pool;
        let label = null;
        if (toks.length === 2) {
            if (!parser.validCat(toks[1])) {
                return ERR_DOMAIN;
            }
            label = toks[1];
            pool = this.expenses().filter((e) => e.cat === label);
        } else {
            pool = Object.keys(this.entries).map((k) => this.entries[k]);
        }
        pool.sort((a, b) => {
            if (a.cents !== b.cents) {
                return b.cents - a.cents;
            }
            if (a.cat !== b.cat) {
                return a.cat < b.cat ? -1 : 1;
            }
            return a.id < b.id ? -1 : a.id > b.id ? 1 : 0;
        });
        let total = 0;
        for (const e of pool) {
            total += e.cents;
        }
        const out = ["LIST " + pool.length.toString() + " " + total.toString()];
        for (const e of pool) {
            out.push(e.id + " " + e.kind + " " + e.cat + " " + e.cents.toString());
        }
        return out.join("\n");
    }

    categorySpans() {
        return algo.aggregate(this.expenses(), (e) => e.cat, "OUT");
    }

    doReport() {
        const spans = this.categorySpans();
        const keys = Object.keys(spans).sort((a, b) => {
            if (spans[a] !== spans[b]) {
                return spans[b] - spans[a];
            }
            return a < b ? -1 : 1;
        });
        const out = [];
        for (const cat of keys) {
            const spent = spans[cat];
            const goal = this.goals[cat] === undefined ? 0 : this.goals[cat];
            let ratio;
            let status;
            if (goal > 0) {
                ratio = algo.pct(spent, goal);
                if (spent > goal) {
                    status = "OVER";
                } else if (spent === goal) {
                    status = "MET";
                } else {
                    status = "UNDER";
                }
            } else {
                ratio = "-";
                status = "NONE";
            }
            out.push("R " + cat + " " + spent.toString() + " " + goal.toString() + " " + ratio + " " + status);
        }
        const inc = this.incomes().reduce((acc, e) => acc + e.cents, 0);
        const spent = this.expenses().reduce((acc, e) => acc + e.cents, 0);
        const bal = inc - spent;
        out.push("BAL " + inc.toString() + " " + spent.toString() + " " + bal.toString() + " " + algo.pct(bal, inc));
        return out.join("\n");
    }

    doOptimize(toks) {
        const target = parser.toCents(toks[1]);
        if (target === undefined) {
            return ERR_SYNTAX;
        }
        if (target <= 0) {
            return ERR_DOMAIN;
        }
        const res = algo.greedyCut(this.expenses(), target);
        let total = 0;
        for (const e of this.expenses()) {
            total += e.cents;
        }
        if (res.chosen === null) {
            return "OPT IMPOSSIBLE " + res.acc.toString();
        }
        const out = ["OPT " + res.chosen.length.toString() + " " + res.acc.toString() + " " + (total - res.acc).toString()];
        for (const e of res.chosen) {
            out.push(e.id + " " + e.cat + " " + e.cents.toString());
        }
        return out.join("\n");
    }

    doSuggest(toks) {
        const n = parser.toCents(toks[1]);
        if (n === undefined) {
            return ERR_SYNTAX;
        }
        if (n <= 0) {
            return ERR_DOMAIN;
        }
        const spans = this.categorySpans();
        const total = Object.keys(spans).reduce((acc, k) => acc + spans[k], 0);
        const items = algo.topCategories(spans, n);
        const out = ["SUG " + items.length.toString()];
        for (const item of items) {
            out.push(item.cat + " " + item.spent.toString() + " " + algo.pct(item.spent, total));
        }
        return out.join("\n");
    }

    doUndo() {
        if (this.ledger.length === 0) {
            return "ERR UNDO_EMPTY";
        }
        const act = this.ledger.pop();
        if (act.op === "INCOME" || act.op === "EXPENSE") {
            delete this.entries[act.payload[0]];
        } else if (act.op === "DEL") {
            const old = act.payload;
            this.entries[old.id] = old;
        } else if (act.op === "GOAL") {
            const cat = act.payload[0];
            const prev = act.payload[1];
            if (prev === null) {
                delete this.goals[cat];
            } else {
                this.goals[cat] = prev;
            }
        }
        return "OK UNDO " + act.op;
    }

    doStats() {
        const allr = Object.keys(this.entries).map((k) => this.entries[k]);
        const st = algo.balanceStats(allr);
        const cats = Object.keys(this.categorySpans()).length;
        return (
            "STATS inc=" + this.incomes().length.toString() +
            " exp=" + this.expenses().length.toString() +
            " cats=" + cats.toString() +
            " goals=" + Object.keys(this.goals).length.toString() +
            " ledger=" + this.ledger.length.toString() +
            " max=" + st.max.toString() +
            " min=" + st.min.toString() +
            " avg=" + algo.fmt2(st.avg)
        );
    }
}

module.exports = { Engine };
