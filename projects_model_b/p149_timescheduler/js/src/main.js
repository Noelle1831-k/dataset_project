"use strict";

const fs = require("fs");
const { CommandError, tokenize, parseInteger, parseId, parseTitle, parseStatus, parseFilterArgs } = require("./lexer");
const { createTask, renderTask } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterLines, leaderboardLines } = require("./search");
const { renderReport } = require("./metrics");

function handleCommand(tokens, context) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "REGISTER") {
    if (args.length !== 4) throw new CommandError("SYNTAX");
    const task = createTask(
      parseId(args[0]), parseTitle(args[1]),
      parseInteger(args[2], 0, 100), parseInteger(args[3], 1, 1440)
    );
    context.engine.register(task);
    return { ok: true, lines: ["OK REGISTERED " + task.taskId], stop: false };
  }
  if (command === "UPDATE") {
    if (args.length !== 3) throw new CommandError("SYNTAX");
    const taskId = parseId(args[0]);
    const field = args[1].toLowerCase();
    let value;
    if (field === "title") value = parseTitle(args[2]);
    else if (field === "priority") value = parseInteger(args[2], 0, 100);
    else if (field === "duration") value = parseInteger(args[2], 1, 1440);
    else if (field === "status") value = parseStatus(args[2]);
    else throw new CommandError("FIELD");
    context.engine.update(taskId, field, value);
    return { ok: true, lines: ["OK UPDATED " + taskId + " " + field], stop: false };
  }
  if (command === "SCHEDULE") {
    if (args.length !== 2) throw new CommandError("SYNTAX");
    const taskId = parseId(args[0]);
    context.engine.schedule(taskId, parseInteger(args[1], 0, 1439));
    const task = context.repository.get(taskId);
    return {
      ok: true,
      lines: ["OK SCHEDULED " + task.taskId + " " + task.start + " " + (task.start + task.duration)],
      stop: false,
    };
  }
  if (command === "REMOVE") {
    if (args.length !== 1) throw new CommandError("SYNTAX");
    const taskId = parseId(args[0]);
    context.engine.remove(taskId);
    return { ok: true, lines: ["OK REMOVED " + taskId], stop: false };
  }
  if (command === "ROLLBACK") {
    if (args.length !== 1) throw new CommandError("SYNTAX");
    const count = parseInteger(args[0], 1, 100);
    context.engine.rollback(count);
    return { ok: true, lines: ["OK ROLLED_BACK " + count], stop: false };
  }
  if (command === "INSPECT") {
    if (args.length !== 1) throw new CommandError("SYNTAX");
    const task = context.repository.get(parseId(args[0]));
    if (task === undefined) throw new CommandError("NOT_FOUND");
    return { ok: true, lines: [renderTask(task)], stop: false };
  }
  if (command === "FILTER") {
    return { ok: true, lines: filterLines(context.repository.allTasks(), parseFilterArgs(args)), stop: false };
  }
  if (command === "LEADERBOARD") {
    if (args.length !== 1) throw new CommandError("SYNTAX");
    const count = parseInteger(args[0], 1, 50);
    return { ok: true, lines: leaderboardLines(context.repository.allTasks(), count), stop: false };
  }
  if (command === "REPORT") {
    if (args.length !== 0) throw new CommandError("SYNTAX");
    return { ok: true, lines: [renderReport(context.repository.allTasks())], stop: false };
  }
  throw new CommandError("UNKNOWN_CMD");
}

function run() {
  const repository = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(repository, journal);
  const context = { repository, journal, engine };
  const input = fs.readFileSync(0, "utf8");
  for (const rawLine of input.split(/\r?\n/)) {
    const line = rawLine.trim();
    if (line === "") continue;
    const tokens = tokenize(line);
    if (["EXIT", "QUIT"].includes(tokens[0].toUpperCase())) return 0;
    try {
      const result = handleCommand(tokens, context);
      if (result.lines.length > 0) process.stdout.write(result.lines.join("\n") + "\n");
    } catch (error) {
      if (error instanceof CommandError) process.stdout.write("ERR " + error.code + "\n");
      else process.stdout.write("ERR INTERNAL\n");
    }
  }
  return 0;
}

process.exitCode = run();
