"use strict";

const { argCount, isDigits, parseId, parseMoney, parseDay, parseBounded } = require("./parser");
const { MAX_MONEY, MAX_BALANCE, validCategory } = require("./parser");
const { Expense, Goal } = require("./store");
const { applyUndo } = require("./history");

function overdraftWarning(state, category) {
  const limit = state.budgets.get(category);
  if (limit === undefined) {
    return [];
  }
  const spend = state.categorySpend(category);
  if (spend > limit) {
    return ["WARN OVER " + category + " " + spend + " " + limit];
  }
  return [];
}

function cmdSetup(state, args) {
  if (!argCount(args, 1)) {
    return ["ERR ARGS"];
  }
  if (state.initialized) {
    return ["ERR ALREADY"];
  }
  if (!isDigits(args[0])) {
    return ["ERR ARG"];
  }
  const balance = parseBounded(args[0], MAX_BALANCE);
  if (balance === null) {
    return ["ERR RANGE"];
  }
  state.activate(balance);
  return ["OK SETUP " + balance];
}

function cmdAdd(state, history, args) {
  if (!argCount(args, 4)) {
    return ["ERR ARGS"];
  }
  if (!state.initialized) {
    return ["ERR NOINIT"];
  }
  if (!isDigits(args[0]) || !validCategory(args[1])) {
    return ["ERR ARG"];
  }
  if (!isDigits(args[2]) || !isDigits(args[3])) {
    return ["ERR ARG"];
  }
  const eid = parseId(args[0]);
  if (eid === null) {
    return ["ERR RANGE"];
  }
  const amount = parseMoney(args[2]);
  if (amount === null || amount === 0) {
    return ["ERR RANGE"];
  }
  const day = parseDay(args[3]);
  if (day === null) {
    return ["ERR RANGE"];
  }
  if (state.getExpense(eid) !== undefined) {
    return ["ERR DUP"];
  }
  const expense = new Expense(eid, args[1], amount, day);
  state.addExpense(expense);
  history.push({ kind: "ADD", id: eid });
  const lines = ["OK ADD " + eid + " " + state.categorySpend(expense.category)];
  return lines.concat(overdraftWarning(state, expense.category));
}

function cmdUpd(state, history, args) {
  if (!argCount(args, 3)) {
    return ["ERR ARGS"];
  }
  if (!state.initialized) {
    return ["ERR NOINIT"];
  }
  if (!isDigits(args[0]) || !isDigits(args[1]) || !isDigits(args[2])) {
    return ["ERR ARG"];
  }
  const eid = parseId(args[0]);
  const amount = parseMoney(args[1]);
  const day = parseDay(args[2]);
  if (eid === null || amount === null || amount === 0 || day === null) {
    return ["ERR RANGE"];
  }
  const expense = state.getExpense(eid);
  if (expense === undefined) {
    return ["ERR NOENT"];
  }
  history.push({ kind: "UPD", id: eid, amount: expense.amount, day: expense.day });
  expense.amount = amount;
  expense.day = day;
  const lines = ["OK UPD " + eid + " " + state.categorySpend(expense.category)];
  return lines.concat(overdraftWarning(state, expense.category));
}

function cmdDel(state, history, args) {
  if (!argCount(args, 1)) {
    return ["ERR ARGS"];
  }
  if (!state.initialized) {
    return ["ERR NOINIT"];
  }
  if (!isDigits(args[0])) {
    return ["ERR ARG"];
  }
  const eid = parseId(args[0]);
  if (eid === null) {
    return ["ERR RANGE"];
  }
  const expense = state.getExpense(eid);
  if (expense === undefined) {
    return ["ERR NOENT"];
  }
  state.dropExpense(eid);
  history.push({ kind: "DEL", id: eid, expense: expense });
  return ["OK DEL " + eid];
}

function cmdBudget(state, history, args) {
  if (!argCount(args, 2)) {
    return ["ERR ARGS"];
  }
  if (!state.initialized) {
    return ["ERR NOINIT"];
  }
  if (!validCategory(args[0]) || !isDigits(args[1])) {
    return ["ERR ARG"];
  }
  const limit = parseBounded(args[1], MAX_MONEY);
  if (limit === null) {
    return ["ERR RANGE"];
  }
  const category = args[0];
  const previous = state.budgets.get(category);
  history.push({ kind: "BUDGET", category: category, prev: previous });
  if (limit === 0) {
    state.budgets.delete(category);
  } else {
    state.budgets.set(category, limit);
  }
  return ["OK BUDGET " + category + " " + limit];
}

function cmdGoal(state, history, args) {
  if (!argCount(args, 3)) {
    return ["ERR ARGS"];
  }
  if (!state.initialized) {
    return ["ERR NOINIT"];
  }
  for (const token of args) {
    if (!isDigits(token)) {
      return ["ERR ARG"];
    }
  }
  const gid = parseId(args[0]);
  const target = parseMoney(args[1]);
  const monthly = parseMoney(args[2]);
  if (gid === null || target === null || monthly === null) {
    return ["ERR RANGE"];
  }
  if (target === 0 || monthly === 0) {
    return ["ERR RANGE"];
  }
  if (state.getGoal(gid) !== undefined) {
    return ["ERR DUP"];
  }
  state.addGoal(new Goal(gid, target, monthly));
  history.push({ kind: "GOAL", id: gid });
  const months = Math.floor((target + monthly - 1) / monthly);
  return ["OK GOAL " + gid + " " + months];
}

function cmdSave(state, history, args) {
  if (!argCount(args, 2)) {
    return ["ERR ARGS"];
  }
  if (!state.initialized) {
    return ["ERR NOINIT"];
  }
  if (!isDigits(args[0]) || !isDigits(args[1])) {
    return ["ERR ARG"];
  }
  const gid = parseId(args[0]);
  const amount = parseMoney(args[1]);
  if (gid === null || amount === null || amount === 0) {
    return ["ERR RANGE"];
  }
  const goal = state.getGoal(gid);
  if (goal === undefined) {
    return ["ERR NOENT"];
  }
  if (goal.saved + amount > MAX_MONEY) {
    return ["ERR RANGE"];
  }
  goal.saved += amount;
  history.push({ kind: "SAVE", id: gid, amount: amount });
  let pct = Math.floor((goal.saved * 10000) / goal.target);
  if (pct > 10000) {
    pct = 10000;
  }
  const status = goal.saved >= goal.target ? "DONE" : "SAVING";
  return ["OK SAVE " + gid + " " + goal.saved + " " + pct + " " + status];
}

function cmdUndo(state, history, args) {
  if (args.length !== 0) {
    return ["ERR ARGS"];
  }
  const record = history.pop();
  if (record === null) {
    return ["ERR EMPTY"];
  }
  return ["OK UNDO " + applyUndo(record, state)];
}

module.exports = {
  cmdSetup,
  cmdAdd,
  cmdUpd,
  cmdDel,
  cmdBudget,
  cmdGoal,
  cmdSave,
  cmdUndo,
  overdraftWarning,
};
