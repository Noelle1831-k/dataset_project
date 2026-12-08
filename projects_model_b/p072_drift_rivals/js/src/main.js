"use strict";

const fs = require("fs");
const { CommandError, CARS } = require("./domain.js");
const { parseIntStrict, splitCommand } = require("./lexer.js");
const { evaluateMetrics, renderBoard, renderStats } = require("./metrics.js");
const { createEngine } = require("./ops.js");
const { leaderboard } = require("./search.js");

function parseBoardOptions(options) {
  const allowed = ["top", "car", "min"];
  for (const key of Object.keys(options)) {
    if (!allowed.includes(key)) throw new CommandError("ARG");
  }
  const top = parseIntStrict(options.top === undefined ? "10" : options.top, 1, 100);
  const minimum = parseIntStrict(options.min === undefined ? "0" : options.min, 0, 1000000000000);
  let car = null;
  if (options.car !== undefined) {
    car = options.car.toUpperCase();
    if (!CARS.includes(car)) throw new CommandError("RANGE");
  }
  return { top, car, minimum };
}

function dispatch(command, options, engine) {
  if (command === "REGISTER") return [engine.register(options)];
  if (command === "RUN") return [engine.run(options)];
  if (command === "UPDATE") return [engine.update(options)];
  if (command === "REMOVE") return [engine.remove(options)];
  if (command === "ROLLBACK") return [engine.rollback(options)];
  if (command === "LEADERBOARD") {
    const args = parseBoardOptions(options);
    const board = leaderboard(engine.registry.rivals, args.top, args.car, args.minimum);
    return renderBoard(board.rows, board.eligible);
  }
  if (command === "STATS") {
    if (Object.keys(options).length !== 0) throw new CommandError("ARG");
    return [renderStats(evaluateMetrics(engine.registry))];
  }
  throw new CommandError("UNKNOWN_COMMAND");
}

function handleLine(line, engine) {
  try {
    const parsed = splitCommand(line);
    return dispatch(parsed.command, parsed.options, engine);
  } catch (error) {
    if (error instanceof CommandError) return [`ERR ${error.code}`];
    return ["ERR INTERNAL"];
  }
}

function runCli() {
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  const engine = createEngine();
  const output = [];
  for (const raw of lines) {
    const line = raw.trim();
    if (line === "") continue;
    if (line.toUpperCase() === "EXIT" || line.toUpperCase() === "QUIT") break;
    for (const result of handleLine(line, engine)) output.push(result);
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

if (require.main === module) {
  runCli();
  process.exitCode = 0;
}

module.exports = { parseBoardOptions, dispatch, handleLine, runCli };
