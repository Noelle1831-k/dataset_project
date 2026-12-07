"use strict";

const fs = require("fs");
const { tokenize, parseInteger, parsePositive, validId, validName } =
  require("./parser");
const { MONEY_LIMIT, Store } = require("./store");
const { History } = require("./history");
const { openAccount, deposit, withdraw, setGoal, undo } = require("./mutations");
const { queryAccounts } = require("./query");
const { renderTop } = require("./ranking");
const { reportLines, statsLines } = require("./analytics");

function dispatch(store, hist, cmd, args) {
  if (cmd === "OPEN") {
    if (args.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const id = args[0];
    const name = args[1];
    if (!validId(id) || !validName(name)) {
      return ["ERR ARGS"];
    }
    const parsed = parseInteger(args[2]);
    if (!parsed.ok || parsed.value < 0 || parsed.value > MONEY_LIMIT) {
      return ["ERR ARGS"];
    }
    return openAccount(store, hist, id, name, parsed.value);
  }
  if (cmd === "DEPOSIT" || cmd === "WITHDRAW") {
    if (args.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const id = args[0];
    if (!validId(id)) {
      return ["ERR ARGS"];
    }
    const parsed = parsePositive(args[1]);
    if (!parsed.ok || parsed.value > MONEY_LIMIT) {
      return ["ERR ARGS"];
    }
    if (cmd === "DEPOSIT") {
      return deposit(store, hist, id, parsed.value);
    }
    return withdraw(store, hist, id, parsed.value);
  }
  if (cmd === "SETGOAL") {
    if (args.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const id = args[0];
    if (!validId(id)) {
      return ["ERR ARGS"];
    }
    const parsed = parseInteger(args[1]);
    if (!parsed.ok || parsed.value < 0 || parsed.value > MONEY_LIMIT) {
      return ["ERR ARGS"];
    }
    return setGoal(store, hist, id, parsed.value);
  }
  if (cmd === "UNDO") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return undo(store, hist);
  }
  if (cmd === "TOP") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const parsed = parsePositive(args[0]);
    if (!parsed.ok) {
      return ["ERR ARGS"];
    }
    return renderTop(store, parsed.value);
  }
  if (cmd === "QUERY") {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const prefix = args[0];
    if (prefix !== "-" && !validId(prefix)) {
      return ["ERR ARGS"];
    }
    return queryAccounts(store, prefix);
  }
  if (cmd === "REPORT") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return reportLines(store);
  }
  if (cmd === "STATS") {
    if (args.length !== 0) {
      return ["ERR SYNTAX"];
    }
    return statsLines(store);
  }
  return ["ERR SYNTAX"];
}

function run(lines) {
  const store = new Store();
  const hist = new History();
  const out = [];
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    const cmd = tokens[0];
    if (cmd === "QUIT" || cmd === "EOF") {
      break;
    }
    let produced;
    try {
      produced = dispatch(store, hist, cmd, tokens.slice(1));
    } catch (err) {
      produced = ["ERR SYNTAX"];
    }
    for (const row of produced) {
      out.push(row);
    }
  }
  return out;
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const rows = run(data.split("\n"));
  if (rows.length > 0) {
    process.stdout.write(rows.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, main };
