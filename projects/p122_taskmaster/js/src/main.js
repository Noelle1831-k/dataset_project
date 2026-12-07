"use strict";

const fs = require("fs");
const parser = require("./parser");
const mutations = require("./mutations");
const query = require("./query");
const analytics = require("./analytics");
const { History } = require("./history");
const { Store } = require("./store");

function execute(tokens, store, history) {
  const cmd = tokens[0];
  if (cmd === "ADD") {
    if (tokens.length !== 6) {
      return ["ERR SYNTAX"];
    }
    const tid = parser.parseInteger(tokens[1], 1, parser.MAX_ID);
    if (tid === null) {
      return ["ERR ID"];
    }
    const priority = parser.parseInteger(tokens[3], 1, 5);
    const duration = parser.parseInteger(tokens[4], 1, parser.MAX_DURATION);
    const deadline = parser.parseInteger(tokens[5], 1, parser.MAX_DEADLINE);
    if (!parser.isName(tokens[2]) || priority === null || duration === null || deadline === null) {
      return ["ERR ARG"];
    }
    const snapshot = store.snapshot();
    const code = mutations.addTask(store, tid, tokens[2], priority, duration, deadline);
    if (code !== null) {
      return ["ERR " + code];
    }
    history.record(snapshot);
    return ["OK ADD " + tid];
  }
  if (cmd === "UPDATE") {
    if (tokens.length !== 5) {
      return ["ERR SYNTAX"];
    }
    const tid = parser.parseInteger(tokens[1], 1, parser.MAX_ID);
    if (tid === null) {
      return ["ERR ID"];
    }
    const priority = parser.parseInteger(tokens[2], 1, 5);
    const duration = parser.parseInteger(tokens[3], 1, parser.MAX_DURATION);
    const deadline = parser.parseInteger(tokens[4], 1, parser.MAX_DEADLINE);
    if (priority === null || duration === null || deadline === null) {
      return ["ERR ARG"];
    }
    const snapshot = store.snapshot();
    const code = mutations.updateTask(store, tid, priority, duration, deadline);
    if (code !== null) {
      return ["ERR " + code];
    }
    history.record(snapshot);
    return ["OK UPDATE " + tid];
  }
  if (cmd === "DONE") {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const tid = parser.parseInteger(tokens[1], 1, parser.MAX_ID);
    if (tid === null) {
      return ["ERR ID"];
    }
    const actual = parser.parseInteger(tokens[2], 0, 1440);
    if (actual === null) {
      return ["ERR ARG"];
    }
    const snapshot = store.snapshot();
    const code = mutations.doneTask(store, tid, actual);
    if (code !== null) {
      return ["ERR " + code];
    }
    history.record(snapshot);
    return ["OK DONE " + tid + " " + actual];
  }
  if (cmd === "DEL") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const tid = parser.parseInteger(tokens[1], 1, parser.MAX_ID);
    if (tid === null) {
      return ["ERR ID"];
    }
    const snapshot = store.snapshot();
    const code = mutations.deleteTask(store, tid);
    if (code !== null) {
      return ["ERR " + code];
    }
    history.record(snapshot);
    return ["OK DEL " + tid];
  }
  if (cmd === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const frame = history.undo();
    if (frame === null) {
      return ["ERR EMPTY"];
    }
    store.restore(frame);
    return ["OK UNDO"];
  }
  if (cmd === "LIST") {
    if (tokens.length !== 3) {
      return ["ERR SYNTAX"];
    }
    const limit = parser.parseInteger(tokens[2], 1, 100);
    if (!parser.isMode(tokens[1]) || limit === null) {
      return ["ERR ARG"];
    }
    const selected = query.listTasks(store, tokens[1], limit);
    const lines = [];
    for (const task of selected) {
      lines.push("TASK " + task.tid + " " + task.name + " " + task.priority +
        " " + task.duration + " " + task.deadline + " " +
        parser.statusToken(task.status) + " " + task.start + " " + task.finish);
    }
    lines.push("COUNT " + selected.length);
    return lines;
  }
  if (cmd === "SCHED") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const start = parser.parseInteger(tokens[1], 0, parser.MAX_DEADLINE);
    if (start === null) {
      return ["ERR ARG"];
    }
    const snapshot = store.snapshot();
    const result = mutations.scheduleTasks(store, start);
    if (result.slots.length > 0) {
      history.record(snapshot);
    }
    const lines = [];
    for (const task of result.slots) {
      lines.push("SLOT " + task.tid + " " + task.start + " " + task.finish);
    }
    lines.push("SCHEDULED " + result.slots.length + " MISSED " + result.missed +
      " END " + result.cursor);
    return lines;
  }
  if (cmd === "STATS") {
    if (tokens.length !== 1) {
      return ["ERR SYNTAX"];
    }
    return analytics.statsLines(store.tasks);
  }
  return ["ERR SYNTAX"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const store = new Store();
  const history = new History();
  const output = [];
  for (const line of input.split("\n")) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      output.push("ERR SYNTAX");
      continue;
    }
    const lines = execute(tokens, store, history);
    for (const text of lines) {
      output.push(text);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
