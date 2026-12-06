"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { History } = require("./history");
const { Store } = require("./store");

const MAX_AMOUNT = 100000000;

function handle(store, history, tokens) {
  const command = tokens[0];
  if (command === "ADD") {
    if (tokens.length !== 5) {
      return ["ERR ARG"];
    }
    const expenseId = tokens[1];
    const category = tokens[2];
    if (!parser.tokenOk(expenseId) || !parser.tokenOk(category)) {
      return ["ERR SYNTAX"];
    }
    const amount = parser.asInt(tokens[3]);
    const day = parser.asInt(tokens[4]);
    if (amount === null || day === null) {
      return ["ERR SYNTAX"];
    }
    if (!parser.inRange(amount, 0, MAX_AMOUNT) || !parser.inRange(day, 1, 366)) {
      return ["ERR RANGE"];
    }
    const error = mutations.addExpense(store, history, expenseId, category, amount, day);
    if (error !== null) {
      return ["ERR " + error];
    }
    return ["OK " + store.count()];
  }
  if (command === "UPD") {
    if (tokens.length !== 4) {
      return ["ERR ARG"];
    }
    const expenseId = tokens[1];
    const category = tokens[3];
    if (!parser.tokenOk(expenseId) || !parser.tokenOk(category)) {
      return ["ERR SYNTAX"];
    }
    const amount = parser.asInt(tokens[2]);
    if (amount === null) {
      return ["ERR SYNTAX"];
    }
    if (!parser.inRange(amount, 0, MAX_AMOUNT)) {
      return ["ERR RANGE"];
    }
    const error = mutations.updateExpense(store, history, expenseId, amount, category);
    if (error !== null) {
      return ["ERR " + error];
    }
    return ["OK " + store.count()];
  }
  if (command === "DEL") {
    if (tokens.length !== 2) {
      return ["ERR ARG"];
    }
    if (!parser.tokenOk(tokens[1])) {
      return ["ERR SYNTAX"];
    }
    const error = mutations.deleteExpense(store, history, tokens[1]);
    if (error !== null) {
      return ["ERR " + error];
    }
    return ["OK " + store.count()];
  }
  if (command === "BUDGET") {
    if (tokens.length !== 3) {
      return ["ERR ARG"];
    }
    const category = tokens[1];
    if (!parser.tokenOk(category)) {
      return ["ERR SYNTAX"];
    }
    const limit = parser.asInt(tokens[2]);
    if (limit === null) {
      return ["ERR SYNTAX"];
    }
    if (!parser.inRange(limit, 0, MAX_AMOUNT)) {
      return ["ERR RANGE"];
    }
    const error = mutations.setBudget(store, history, category, limit);
    if (error !== null) {
      return ["ERR " + error];
    }
    return ["OK BUDGET " + category + " " + limit];
  }
  if (command === "TOP") {
    if (tokens.length !== 2) {
      return ["ERR ARG"];
    }
    const k = parser.asInt(tokens[1]);
    if (k === null) {
      return ["ERR SYNTAX"];
    }
    if (!parser.inRange(k, 1, ranking.MAX_TOP)) {
      return ["ERR RANGE"];
    }
    const items = ranking.topExpenses(store, k);
    const lines = ["TOPLIST " + items.length];
    let index = 1;
    for (const item of items) {
      lines.push(
        "TOP " + index + " " + item.id + " " + item.amount + " " + item.cat + " " + item.day
      );
      index += 1;
    }
    return lines;
  }
  if (command === "RANGE") {
    if (tokens.length !== 3) {
      return ["ERR ARG"];
    }
    const low = parser.asInt(tokens[1]);
    const high = parser.asInt(tokens[2]);
    if (low === null || high === null) {
      return ["ERR SYNTAX"];
    }
    if (!parser.inRange(low, 0, 366) || !parser.inRange(high, 0, 366)) {
      return ["ERR RANGE"];
    }
    if (low > high) {
      return ["ERR RANGE"];
    }
    const items = query.rangeScan(store, low, high);
    const lines = ["RANGE " + items.length];
    for (const item of items) {
      lines.push("ROW " + item.id + " " + item.cat + " " + item.amount + " " + item.day);
    }
    return lines;
  }
  if (command === "REPORT") {
    if (tokens.length !== 2) {
      return ["ERR ARG"];
    }
    if (!parser.tokenOk(tokens[1])) {
      return ["ERR SYNTAX"];
    }
    const report = analytics.categoryReport(store, tokens[1]);
    return [analytics.formatReport(tokens[1], report)];
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    return [analytics.overallStats(store)];
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    const kind = mutations.undo(store, history);
    if (kind === null) {
      return ["ERR EMPTY_HISTORY"];
    }
    return ["OK UNDO " + kind];
  }
  return ["ERR UNKNOWN"];
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const rawLines = input.split("\n");
  const store = new Store();
  const history = new History();
  const output = [];
  for (const raw of rawLines) {
    const tokens = parser.parseLine(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const lines = handle(store, history, tokens);
    for (const line of lines) {
      output.push(line);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

run();
