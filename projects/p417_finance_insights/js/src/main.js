const fs = require("fs");
const analytics = require("./analytics");
const historyModule = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const storeModule = require("./store");

const ActionHistory = historyModule.ActionHistory;
const LedgerStore = storeModule.LedgerStore;

function emit(text) {
  process.stdout.write(text + "\n");
}

function runAdd(store, history, tokens) {
  if (tokens.length !== 6) {
    return "ARGS";
  }
  const ident = parser.parseId(tokens[1]);
  const typ = parser.parseType(tokens[2]);
  const amount = parser.parseAmount(tokens[3]);
  const category = parser.parseCategory(tokens[4]);
  const date = parser.parseDate(tokens[5]);
  const status = mutations.addTransaction(store, history, ident, typ, amount, category, date);
  if (status !== "OK") {
    return status;
  }
  emit(`OK ADD ${ident}`);
  return "";
}

function runUpdate(store, history, tokens) {
  if (tokens.length !== 6) {
    return "ARGS";
  }
  const ident = parser.parseId(tokens[1]);
  const typ = parser.parseType(tokens[2]);
  const amount = parser.parseAmount(tokens[3]);
  const category = parser.parseCategory(tokens[4]);
  const date = parser.parseDate(tokens[5]);
  const status = mutations.updateTransaction(store, history, ident, typ, amount, category, date);
  if (status !== "OK") {
    return status;
  }
  emit(`OK UPDATE ${ident}`);
  return "";
}

function runDelete(store, history, tokens) {
  if (tokens.length !== 2) {
    return "ARGS";
  }
  const ident = parser.parseId(tokens[1]);
  const status = mutations.deleteTransaction(store, history, ident);
  if (status !== "OK") {
    return status;
  }
  emit(`OK DEL ${ident}`);
  return "";
}

function runUndo(store, history, tokens) {
  if (tokens.length !== 1) {
    return "ARGS";
  }
  const result = mutations.applyUndo(store, history);
  if (result === null) {
    return "EMPTY_HISTORY";
  }
  emit(`OK UNDO ${result.kind} ${result.id}`);
  return "";
}

function runList(store, tokens) {
  if (tokens.length !== 5) {
    return "ARGS";
  }
  const typeFilter = parser.parseFilterType(tokens[1]);
  const category = parser.parseFilterCategory(tokens[2]);
  const start = parser.parseDate(tokens[3]);
  const end = parser.parseDate(tokens[4]);
  if (start > end) {
    return "BAD_RANGE";
  }
  const selected = query.orderedSelection(store, typeFilter, category, start, end);
  emit(`LIST ${selected.length}`);
  for (const item of selected) {
    emit(`${item.id} ${item.type} ${item.amount} ${item.category} ${item.date}`);
  }
  return "";
}

function runStats(store, tokens) {
  if (tokens.length !== 1) {
    return "ARGS";
  }
  emit(analytics.formatSummary(analytics.summarize(store)));
  return "";
}

function runTop(store, tokens) {
  if (tokens.length !== 2) {
    return "ARGS";
  }
  const limit = parser.parsePositive(tokens[1], "BAD_K");
  const rows = ranking.topCategories(store, limit);
  emit(`TOP ${rows.length}`);
  for (const row of rows) {
    emit(`${row.category} ${row.net} ${row.income} ${row.expense} ${row.count}`);
  }
  return "";
}

function dispatch(store, history, tokens) {
  const command = tokens[0];
  try {
    if (command === "ADD") {
      return runAdd(store, history, tokens);
    }
    if (command === "UPDATE") {
      return runUpdate(store, history, tokens);
    }
    if (command === "DEL") {
      return runDelete(store, history, tokens);
    }
    if (command === "UNDO") {
      return runUndo(store, history, tokens);
    }
    if (command === "LIST") {
      return runList(store, tokens);
    }
    if (command === "STATS") {
      return runStats(store, tokens);
    }
    if (command === "TOP") {
      return runTop(store, tokens);
    }
    return "UNKNOWN_CMD";
  } catch (error) {
    return error.message;
  }
}

function main() {
  const store = new LedgerStore();
  const history = new ActionHistory();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split("\n");
  for (const rawLine of lines) {
    const line = rawLine.trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = line.split(/\s+/);
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      emit("ERR ARGS");
      continue;
    }
    const status = dispatch(store, history, tokens);
    if (status !== "") {
      emit(`ERR ${status}`);
    }
  }
}

main();
