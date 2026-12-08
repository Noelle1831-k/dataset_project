"use strict";
const fs = require("fs");
const { tokenizeLine, requireKeys, decodeInt, LexError } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal, JournalError } = require("./journal");
const { createEngine, OperationError } = require("./ops");
const { leaderboard } = require("./search");
const { evaluateMetrics, renderReport, renderRank } = require("./metrics");
function createApp() {
  const registry = createRegistry();
  const journal = createJournal(registry);
  const engine = createEngine(registry, journal);
  function showBoard(fields) {
    requireKeys(fields, ["limit"], ["min_score", "car"]);
    const limit = decodeInt(fields.limit);
    const minScore = decodeInt(fields.min_score === undefined ? "0" : fields.min_score);
    const carId = fields.car === undefined ? null : fields.car;
    if (limit < 1 || limit > 256 || minScore < 0 || minScore > 1000000) throw new OperationError("BAD_ARG");
    if (registry.count() === 0) throw new OperationError("EMPTY");
    const rows = leaderboard(registry.allCars(), limit, minScore, carId);
    const lines = ["LEADERBOARD count=" + rows.length];
    for (const row of rows) lines.push(renderRank(row));
    return lines;
  }
  function handle(line) {
    const parsed = tokenizeLine(line);
    if (parsed === null) return { lines: [], stop: false };
    const command = parsed.command;
    const fields = parsed.fields;
    if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
    if (command === "REGISTER") {
      const data = engine.register(fields);
      return { lines: ["OK REGISTER car=" + data.car], stop: false };
    }
    if (command === "TUNE") {
      const data = engine.tune(fields);
      return { lines: [`OK TUNE car=${data.car} power=${data.power} grip=${data.grip}`], stop: false };
    }
    if (command === "RUN") {
      const data = engine.run(fields);
      return { lines: [`OK RUN car=${data.car} score=${data.score} best=${data.best} runs=${data.runs}`], stop: false };
    }
    if (command === "ROLLBACK") {
      requireKeys(fields, ["steps"]);
      const steps = decodeInt(fields.steps);
      if (steps < 1 || steps > 1000) throw new OperationError("BAD_ARG");
      return { lines: ["OK ROLLBACK restored=" + engine.rollback(steps)], stop: false };
    }
    if (command === "LEADERBOARD") return { lines: showBoard(fields), stop: false };
    if (command === "REPORT") {
      requireKeys(fields, []);
      if (registry.count() === 0) throw new OperationError("EMPTY");
      return { lines: [renderReport(evaluateMetrics(registry.allCars(), registry.runCount()))], stop: false };
    }
    throw new OperationError("UNKNOWN_COMMAND", command);
  }
  return { registry, journal, engine, handle };
}
function runCli() {
  const app = createApp();
  const source = fs.readFileSync(0, "utf8");
  const physical = source.split("\n");
  for (const line of physical) {
    try {
      const result = app.handle(line);
      if (result.lines.length > 0) process.stdout.write(result.lines.join("\n") + "\n");
      if (result.stop) break;
    } catch (error) {
      if (error instanceof LexError || error instanceof OperationError || error instanceof JournalError) {
        process.stdout.write("ERR " + error.code + "\n");
      } else if (error instanceof TypeError || error instanceof RangeError) {
        process.stdout.write("ERR SYNTAX\n");
      } else {
        process.stdout.write("ERR SYNTAX\n");
      }
    }
  }
  return 0;
}
if (require.main === module) process.exit(runCli());
module.exports = { createApp, runCli };
