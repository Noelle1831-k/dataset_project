"use strict";

const fs = require("fs");

const { parseFields, parseInteger, tokenize } = require("./lexer");
const {
  computeStats, renderElements, renderLeaderboard, renderStats,
} = require("./metrics");
const { createOperationEngine } = require("./ops");
const { filterElements, leaderboard, parseFilter } = require("./search");

function handleLine(line, engine) {
  const tokens = tokenize(line);
  if (tokens.length === 0) return { lines: [], stop: false };
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);

  if (command === "EXIT" || command === "QUIT") {
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") return { lines: engine.register(args), stop: false };
  if (command === "UPDATE") return { lines: engine.update(args), stop: false };
  if (command === "REMOVE") return { lines: engine.remove(args), stop: false };
  if (command === "ROLLBACK") return { lines: engine.rollback(args), stop: false };

  if (command === "FILTER") {
    const decoded = parseFilter(args);
    if (!decoded.ok) return { lines: [decoded.error], stop: false };
    const selected = filterElements(engine.repository.all(), decoded.criteria);
    return { lines: renderElements(selected), stop: false };
  }
  if (command === "LEADERBOARD") {
    const decoded = parseFields(args, ["k"]);
    if (!decoded.ok || decoded.fields.k === undefined) {
      return { lines: ["ERR ARG"], stop: false };
    }
    const parsed = parseInteger(decoded.fields.k, 1, 1000000);
    if (!parsed.ok) return { lines: [parsed.error], stop: false };
    const ranked = leaderboard(engine.repository.all(), parsed.value);
    return { lines: renderLeaderboard(ranked), stop: false };
  }
  if (command === "STATS") {
    if (args.length > 0) return { lines: ["ERR ARG"], stop: false };
    const stats = computeStats(engine.repository.all());
    return { lines: renderStats(stats), stop: false };
  }
  return { lines: ["ERR ARG"], stop: false };
}

function run() {
  const engine = createOperationEngine();
  const input = fs.readFileSync(0, "utf8");
  const sourceLines = input.split(/\r?\n/);
  for (const rawLine of sourceLines) {
    if (!rawLine.trim()) continue;
    const result = handleLine(rawLine, engine);
    if (result.lines.length > 0) {
      process.stdout.write(result.lines.join("\n") + "\n");
    }
    if (result.stop) break;
  }
  return 0;
}

if (require.main === module) process.exitCode = run();

module.exports = { handleLine, run };
