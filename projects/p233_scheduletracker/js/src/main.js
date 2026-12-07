"use strict";

const fs = require("fs");
const { stats } = require("./analytics");
const { History } = require("./history");
const { addTask, deleteTask, updateTask } = require("./mutations");
const { CommandError, tokenize } = require("./parser");
const { queryDay } = require("./query");
const { planDay, rankTop } = require("./ranking");
const { Store } = require("./store");

function buildRouter(store, history) {
  return {
    ADD: (args) => [addTask(store, history, args)],
    UPDATE: (args) => [updateTask(store, history, args)],
    DEL: (args) => [deleteTask(store, history, args)],
    QUERY: (args) => queryDay(store, args),
    RANK: (args) => rankTop(store, args),
    PLAN: (args) => planDay(store, args),
    STATS: (args) => {
      if (args.length > 0) {
        throw new CommandError("E_ARG");
      }
      return stats(store);
    },
    UNDO: (args) => {
      const count = history.undoArg(args);
      if (history.depth() === 0) {
        throw new CommandError("E_UNDO");
      }
      const applied = history.undo(store, count);
      return ["U " + String(applied) + " " + String(history.depth())];
    },
  };
}

function run(text, write) {
  const store = new Store();
  const history = new History();
  const router = buildRouter(store, history);
  const lines = [];
  for (const raw of text.split("\n")) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = tokenize(line);
    const command = tokens[0].toUpperCase();
    if (command === "QUIT" || command === "EOF") {
      break;
    }
    const handler = router[command];
    if (handler === undefined) {
      lines.push("ERR E_CMD");
      continue;
    }
    try {
      const produced = handler(tokens.slice(1));
      for (const row of produced) {
        lines.push(row);
      }
    } catch (err) {
      if (err instanceof CommandError) {
        lines.push("ERR " + err.code);
      } else {
        lines.push("ERR E_ARG");
      }
    }
  }
  if (lines.length > 0) {
    write(lines.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input, (payload) => process.stdout.write(payload));
}

if (require.main === module) {
  main();
}

module.exports = { buildRouter, run, main };
