// Command router and stdin-to-stdout session loop for the Node CLI.

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");

function buildEngine() {
  return createOperationEngine(createRegistry(), createJournal());
}

function dispatch(engine, tokens) {
  const command = tokens[0];
  if (command === "REGISTER") return engine.register(tokens[1], tokens[2]);
  if (command === "APPEND") {
    const period = lexer.parseIntStrict(tokens[2], lexer.PERIOD_MIN, lexer.PERIOD_MAX);
    const value = lexer.parseIntStrict(tokens[3], lexer.VALUE_MIN, lexer.VALUE_MAX);
    if (period === null || value === null) return "ERR BADINT";
    return engine.append(tokens[1], period, value);
  }
  if (command === "REMOVE") {
    if (tokens.length === 2) return engine.remove(tokens[1], null);
    const period = lexer.parseIntStrict(tokens[2], lexer.PERIOD_MIN, lexer.PERIOD_MAX);
    if (period === null) return "ERR BADINT";
    return engine.remove(tokens[1], period);
  }
  if (command === "TREND") {
    let window = 0;
    if (tokens.length === 3) {
      window = lexer.parseIntStrict(tokens[2], 2, lexer.WINDOW_MAX);
      if (window === null) return "ERR BADINT";
    }
    return engine.trend(tokens[1], window);
  }
  if (command === "RANK") {
    const metric = tokens[1].toLowerCase();
    if (!search.METRICS.includes(metric)) return "ERR ARG";
    let topk = 5;
    if (tokens.length === 3) {
      topk = lexer.parseIntStrict(tokens[2], lexer.TOPK_MIN, lexer.TOPK_MAX);
      if (topk === null) return "ERR BADINT";
    }
    const ranked = search.rankSeries(engine.snapshot().allSeries(), metric, topk);
    return search.renderRank(ranked, metric).join("\n");
  }
  if (command === "REPORT") {
    const series = engine.registry.get(tokens[1]);
    if (series === undefined) return "ERR NOTFOUND";
    return metrics.renderReport(series);
  }
  if (command === "ROLLBACK") {
    const steps = lexer.parseIntStrict(tokens[1], 0, 1000000);
    if (steps === null) return "ERR BADINT";
    return engine.rollback(steps);
  }
  return "ERR CMD";
}

function runSession(text) {
  const engine = buildEngine();
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = lexer.tokenize(raw);
    if (tokens === null) {
      console.log("ERR SYNTAX");
      continue;
    }
    if (tokens.length === 0) continue;
    const shapeError = lexer.checkShape(tokens);
    if (shapeError !== null) {
      console.log(shapeError);
      continue;
    }
    if (tokens[0] === "EXIT" || tokens[0] === "QUIT") break;
    console.log(dispatch(engine, tokens));
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return runSession(text);
}

if (require.main === module) process.exitCode = main();

module.exports = { buildEngine, dispatch, runSession, main };
