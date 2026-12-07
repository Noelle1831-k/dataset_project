"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const { Store } = require("./store");

function taskArguments(tokens) {
  if (tokens.length !== 5) {
    return null;
  }
  const taskId = parser.parseInteger(tokens[1]);
  const deadline = parser.parseInteger(tokens[2]);
  const duration = parser.parseInteger(tokens[3]);
  const priority = parser.parseInteger(tokens[4]);
  if (!parser.validId(taskId)) {
    return null;
  }
  if (deadline === null || deadline < 0) {
    return null;
  }
  if (duration === null || duration < 1 || duration > 1440) {
    return null;
  }
  if (priority === null || priority < 1 || priority > 10) {
    return null;
  }
  return [taskId, deadline, duration, priority];
}

function singleId(tokens) {
  if (tokens.length !== 2) {
    return null;
  }
  const value = parser.parseInteger(tokens[1]);
  return parser.validId(value) ? value : null;
}

function scheduleRows(bank, horizon) {
  const rows = [];
  let cursor = 0;
  let scheduled = 0;
  for (const task of ranking.scheduleOrder(bank.tasks)) {
    const finish = cursor + task.duration;
    if (finish > horizon) {
      rows.push(`SKIP ${task.id} WINDOW`);
      continue;
    }
    if (finish > task.deadline) {
      rows.push(`SKIP ${task.id} DEADLINE`);
      continue;
    }
    rows.push(`SCHED ${task.id} ${cursor} ${finish}`);
    cursor = finish;
    scheduled += 1;
  }
  rows.push(`END ${scheduled}`);
  return rows;
}

function dispatch(bank, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "ADD" || command === "UPDATE") {
    const fields = taskArguments(tokens);
    if (fields === null) {
      return ["ERR ARG"];
    }
    const error = command === "ADD" ?
      mutations.addTask(bank, ...fields) :
      mutations.updateTask(bank, ...fields);
    if (error !== null) {
      return [`ERR ${error}`];
    }
    const label = command === "ADD" ? "ADD" : "UPD";
    return [`OK ${label} ${fields[0]}`];
  }
  if (command === "DELETE" || command === "COMPLETE") {
    const taskId = singleId(tokens);
    if (taskId === null) {
      return ["ERR ARG"];
    }
    const isDelete = command === "DELETE";
    const error = isDelete ?
      mutations.deleteTask(bank, taskId) :
      mutations.completeTask(bank, taskId);
    if (error !== null) {
      return [`ERR ${error}`];
    }
    return [`OK ${isDelete ? "DEL" : "COMP"} ${taskId}`];
  }
  if (command === "UNDO") {
    if (tokens.length > 2) {
      return ["ERR SYNTAX"];
    }
    let count = 1;
    if (tokens.length === 2) {
      const parsed = parser.parseInteger(tokens[1]);
      if (parsed === null || parsed < 1 || parsed > 100) {
        return ["ERR ARG"];
      }
      count = parsed;
    }
    if (!history.undo(bank, count)) {
      return ["ERR NO_HISTORY"];
    }
    return [`OK UNDO ${count}`];
  }
  if (command === "LIST") {
    if (tokens.length < 2 || !parser.validMode(tokens[1])) {
      return ["ERR ARG"];
    }
    const span = parser.parseRange(tokens);
    if (span === null) {
      return ["ERR ARG"];
    }
    return query.listRows(bank, tokens[1].toLowerCase(), span[0], span[1]);
  }
  if (command === "SCHEDULE") {
    if (tokens.length !== 2) {
      return ["ERR SYNTAX"];
    }
    const horizon = parser.parseInteger(tokens[1]);
    if (horizon === null || horizon < 0) {
      return ["ERR ARG"];
    }
    return scheduleRows(bank, horizon);
  }
  if (command === "STATS") {
    if (tokens.length > 2) {
      return ["ERR SYNTAX"];
    }
    let now = 0;
    if (tokens.length === 2) {
      now = parser.parseInteger(tokens[1]);
      if (now === null || now < 0) {
        return ["ERR ARG"];
      }
    }
    return analytics.statsRows(bank, now);
  }
  return ["ERR SYNTAX"];
}

function main() {
  const bank = new Store();
  const input = fs.readFileSync(0, "utf8");
  const sourceLines = input.split("\n");
  for (const line of sourceLines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const rows = dispatch(bank, tokens);
    process.stdout.write(rows.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { taskArguments, singleId, scheduleRows, dispatch, main };
