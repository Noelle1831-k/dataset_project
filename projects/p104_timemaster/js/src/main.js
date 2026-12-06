"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function errLines(code) {
  return ["ERR " + code];
}

function dispatch(db, tokens) {
  const cmd = tokens[0];
  const args = tokens.slice(1);
  if (cmd === "ADD") {
    const problem = mutations.addTask(db, args);
    if (problem !== null) {
      return errLines(problem);
    }
    return ["OK ADDED " + args[0] + " " + store.taskCount(db)];
  }
  if (cmd === "UPDATE") {
    const problem = mutations.updateTask(db, args);
    if (problem !== null) {
      return errLines(problem);
    }
    return ["OK UPDATED " + args[0] + " " + store.taskCount(db)];
  }
  if (cmd === "DEL") {
    const problem = mutations.deleteTask(db, args);
    if (problem !== null) {
      return errLines(problem);
    }
    return ["OK DELETED " + args[0] + " " + store.taskCount(db)];
  }
  if (cmd === "LIST") {
    if (args.length !== 1) {
      return errLines("ARGS");
    }
    const minimum = parser.parseRanged(args[0], 1, 5);
    if (minimum === null) {
      return errLines("RANGE");
    }
    const picked = query.filterTasks(db, minimum);
    const lines = ["LIST " + picked.length];
    for (let i = 0; i < picked.length; i += 1) {
      const task = picked[i];
      lines.push("TASK " + task.id + " " + task.priority + " " + task.duration + " " + task.slot + " " + task.name);
    }
    return lines;
  }
  if (cmd === "SCHEDULE") {
    if (args.length !== 0) {
      return errLines("ARGS");
    }
    const planned = query.plan(db);
    const lines = ["SCHEDULE " + planned.items.length + " " + planned.makespan];
    for (let i = 0; i < planned.items.length; i += 1) {
      const item = planned.items[i];
      lines.push("ITEM " + item.id + " " + item.start + " " + item.end);
    }
    return lines;
  }
  if (cmd === "TOP") {
    if (args.length !== 1) {
      return errLines("ARGS");
    }
    const limit = parser.parseRanged(args[0], 1, 64);
    if (limit === null) {
      return errLines("RANGE");
    }
    const rows = ranking.topK(db, limit);
    const lines = ["TOP " + rows.length];
    const labelled = ranking.rankRows(rows);
    for (let i = 0; i < labelled.length; i += 1) {
      const row = labelled[i];
      lines.push("RANK " + row.position + " " + row.task.id + " " + row.task.priority + " " + row.task.duration);
    }
    return lines;
  }
  if (cmd === "UNDO") {
    if (args.length !== 1) {
      return errLines("ARGS");
    }
    const count = parser.parseIntStrict(args[0]);
    if (count === null) {
      return errLines("RANGE");
    }
    const outcome = history.undo(db, count);
    if (outcome.problem !== null) {
      return errLines(outcome.problem);
    }
    return ["OK UNDO " + outcome.done + " " + store.taskCount(db)];
  }
  if (cmd === "STATS") {
    if (args.length !== 0) {
      return errLines("ARGS");
    }
    return analytics.statsLines(db);
  }
  return errLines("UNKNOWN");
}

function run(text) {
  const db = store.newStore();
  const rawLines = text.split(/\r?\n/);
  for (let i = 0; i < rawLines.length; i += 1) {
    const line = rawLines[i].trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = parser.splitTokens(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const out = dispatch(db, tokens);
    for (let j = 0; j < out.length; j += 1) {
      console.log(out[j]);
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { errLines, dispatch, run, main };
