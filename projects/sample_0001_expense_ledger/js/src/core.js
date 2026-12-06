"use strict";

const { parsePosInt, tokenize } = require("./parser");
const { computeRangeStats, computeSummaryStats, rankTopCategories } = require("./algo");

class LedgerEngine {
  constructor() {
    this.nextId = 1;
    this.expenses = [];
    this.budgets = {};
    this.catTotals = {};
    this.undoStack = [];
    this.totalCents = 0;
    this.activeCount = 0;
  }

  applyDelta(cat, delta, countDelta) {
    if (this.catTotals[cat] === undefined) {
      this.catTotals[cat] = 0;
    }
    this.catTotals[cat] += delta;
    this.totalCents += delta;
    this.activeCount += countDelta;
  }

  processLine(rawLine) {
    const tokens = tokenize(rawLine);
    if (tokens.length === 0) {
      return { lines: [], stop: false };
    }
    const cmd = tokens[0];

    if (cmd === "QUIT") {
      if (tokens.length !== 1) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      return { lines: [], stop: true };
    }

    if (cmd === "BUDGET") {
      if (tokens.length !== 3) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      const cat = tokens[1];
      const cents = parsePosInt(tokens[2]);
      if (cents === null) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      this.budgets[cat] = cents;
      return { lines: [`OK BUDGET ${cat} ${cents}`], stop: false };
    }

    if (cmd === "ADD") {
      if (tokens.length !== 4) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      const cat = tokens[1];
      const cents = parsePosInt(tokens[2]);
      const label = tokens[3];
      if (cents === null) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      const id = this.nextId;
      this.nextId += 1;
      const item = { id: id, category: cat, cents: cents, label: label, active: true };
      this.expenses.push(item);
      this.applyDelta(cat, cents, 1);
      this.undoStack.push({ kind: "ADD", expenseId: id });
      const lines = [`OK ADD ${id}`];
      const limit = this.budgets[cat];
      if (limit !== undefined && this.catTotals[cat] > limit) {
        lines.push(`ALERT OVER_BUDGET ${cat} ${this.catTotals[cat]}/${limit}`);
      }
      return { lines, stop: false };
    }

    if (cmd === "DEL") {
      if (tokens.length !== 2) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      const eid = parsePosInt(tokens[1]);
      if (eid === null) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      if (eid > this.expenses.length) {
        return { lines: ["ERR NOT_FOUND"], stop: false };
      }
      const exp = this.expenses[eid - 1];
      if (!exp.active) {
        return { lines: ["ERR NOT_FOUND"], stop: false };
      }
      exp.active = false;
      this.applyDelta(exp.category, -exp.cents, -1);
      this.undoStack.push({ kind: "DEL", expenseId: eid });
      return { lines: [`OK DEL ${eid}`], stop: false };
    }

    if (cmd === "UNDO") {
      if (tokens.length !== 1) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      if (this.undoStack.length === 0) {
        return { lines: ["ERR EMPTY_UNDO"], stop: false };
      }
      const action = this.undoStack.pop();
      const exp = this.expenses[action.expenseId - 1];
      if (action.kind === "ADD") {
        exp.active = false;
        this.applyDelta(exp.category, -exp.cents, -1);
        return { lines: [`OK UNDO ADD ${exp.id}`], stop: false };
      } else {
        exp.active = true;
        this.applyDelta(exp.category, exp.cents, 1);
        return { lines: [`OK UNDO DEL ${exp.id}`], stop: false };
      }
    }

    if (cmd === "RANGE") {
      if (tokens.length !== 3) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      const lo = parsePosInt(tokens[1]);
      const hi = parsePosInt(tokens[2]);
      if (lo === null || hi === null || lo > hi) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      const r = computeRangeStats(this.expenses, lo, hi);
      return { lines: [`RANGE ${r.count} ${r.total} ${r.loSeen} ${r.hiSeen}`], stop: false };
    }

    if (cmd === "STATS") {
      if (tokens.length !== 1) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      const s = computeSummaryStats(this.expenses);
      if (s === undefined) {
        return { lines: ["EMPTY"], stop: false };
      }
      return { lines: [`STATS ${s.n} ${s.total} ${s.mean} ${s.median} ${s.outliers}`], stop: false };
    }

    if (cmd === "SUMMARY") {
      if (tokens.length !== 1) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      const lines = [`TOTAL ${this.totalCents} COUNT ${this.activeCount}`];
      const cats = Object.keys(this.catTotals).sort((a, b) => (a < b ? -1 : a > b ? 1 : 0));
      for (let i = 0; i < cats.length; i++) {
        const cat = cats[i];
        const spent = this.catTotals[cat];
        if (spent > 0) {
          const bstr = this.budgets[cat] !== undefined ? String(this.budgets[cat]) : "NONE";
          lines.push(`CAT ${cat} ${spent} ${bstr}`);
        }
      }
      return { lines, stop: false };
    }

    if (cmd === "TOP") {
      if (tokens.length !== 2) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      const k = parsePosInt(tokens[1]);
      if (k === null) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      const ranked = rankTopCategories(this.catTotals, k);
      if (ranked.length === 0) {
        return { lines: ["EMPTY"], stop: false };
      }
      const lines = [];
      for (let i = 0; i < ranked.length; i++) {
        lines.push(`TOP ${i + 1} ${ranked[i].cat} ${ranked[i].spent}`);
      }
      return { lines, stop: false };
    }

    if (cmd === "LIST") {
      if (tokens.length !== 2) {
        return { lines: ["ERR BAD_ARG"], stop: false };
      }
      const cat = tokens[1];
      const lines = [];
      for (let i = 0; i < this.expenses.length; i++) {
        const exp = this.expenses[i];
        if (exp.active && exp.category === cat) {
          lines.push(`ITEM ${exp.id} ${exp.cents} ${exp.label}`);
        }
      }
      if (lines.length === 0) {
        return { lines: ["EMPTY"], stop: false };
      }
      return { lines, stop: false };
    }

    return { lines: ["ERR INVALID_CMD"], stop: false };
  }
}

module.exports = { LedgerEngine };
