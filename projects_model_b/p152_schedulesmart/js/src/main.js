"use strict";

const fs = require("fs");
const { decodeInt, onlyKeys, tokenize } = require("./lexer");
const { renderTask } = require("./domain");
const { createRegistry } = require("./registry");
const { createOperationEngine } = require("./ops");
const { SORT_MODES, filterTasks, scheduleTasks } = require("./search");
const { renderReport, summarize } = require("./metrics");

function handle(engine, command, args) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(args).length > 0) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") {
    return { lines: engine.register(args), stop: false };
  }
  if (command === "UPDATE") {
    return { lines: engine.update(args), stop: false };
  }
  if (command === "REMOVE") {
    return { lines: engine.remove(args), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: engine.rollback(args), stop: false };
  }
  if (command === "INSPECT") {
    if (!onlyKeys(args, ["id"]) || Object.keys(args).length !== 1) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    const task = engine.registry.get(args.id);
    if (task === undefined) {
      return { lines: ["ERR NOT_FOUND"], stop: false };
    }
    return { lines: ["TASK " + renderTask(task)], stop: false };
  }
  if (command === "REPORT") {
    if (Object.keys(args).length > 0) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: [renderReport(summarize(engine.registry.all()))], stop: false };
  }
  if (command === "FILTER") {
    if (!onlyKeys(args, ["min_priority", "max_deadline", "sort", "limit"])) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    const minPriority = decodeInt(args, "min_priority", false, 0, 0, 100);
    const maxDeadline = decodeInt(args, "max_deadline", false, 1000000, 0, 1000000);
    const limit = decodeInt(args, "limit", false, 1000000, 0, 1000000);
    const mode = Object.prototype.hasOwnProperty.call(args, "sort") ? args.sort : "priority";
    if (minPriority === null || maxDeadline === null || limit === null || !SORT_MODES.includes(mode)) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    const selected = filterTasks(engine.registry.all(), minPriority, maxDeadline, mode, limit);
    const lines = selected.map((task) => "ROW " + renderTask(task));
    lines.push(`COUNT n=${selected.length}`);
    return { lines, stop: false };
  }
  if (command === "SCHEDULE") {
    const keys = ["start", "days", "capacity"];
    if (!onlyKeys(args, keys) || Object.keys(args).length !== 3) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    const start = decodeInt(args, "start", true, 0, 0, 1000000);
    const days = decodeInt(args, "days", true, 0, 1, 3650);
    const capacity = decodeInt(args, "capacity", true, 0, 1, 100000);
    if (start === null || days === null || capacity === null) {
      return { lines: ["ERR BAD_ARG"], stop: false };
    }
    return { lines: scheduleTasks(engine.registry.all(), start, days, capacity), stop: false };
  }
  return { lines: ["ERR BAD_CMD"], stop: false };
}

function run(content) {
  const engine = createOperationEngine(createRegistry());
  const inputLines = content.split(/\r?\n/);
  for (let index = 0; index < inputLines.length; index += 1) {
    if (inputLines[index].trim() === "") {
      continue;
    }
    const parsed = tokenize(inputLines[index]);
    if (parsed.error !== null) {
      console.log(`ERR ${parsed.error}`);
      continue;
    }
    const result = handle(engine, parsed.command, parsed.args);
    result.lines.forEach((line) => console.log(line));
    if (result.stop) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run(fs.readFileSync(0, "utf8"));
}

module.exports = { handle, run };
