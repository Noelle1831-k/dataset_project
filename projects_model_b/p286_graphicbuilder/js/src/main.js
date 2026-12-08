"use strict";
const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const search = require("./search");

function errorLine(code) {
  return ["ERR " + code];
}

function handleCommand(engine, name, args) {
  if (name === "EXIT" || name === "QUIT") {
    return { lines: [], stop: true };
  }
  if (name === "DEFINE") {
    const id = lexer.parseIntStrict(args[0]);
    const width = lexer.parseIntStrict(args[2]);
    const height = lexer.parseIntStrict(args[3]);
    const fill = lexer.parseIntStrict(args[4]);
    if (id === null || width === null || height === null || fill === null) {
      return { lines: errorLine("SYNTAX"), stop: false };
    }
    const result = engine.define(id, args[1], width, height, fill);
    return { lines: [result.ok ? result.message : "ERR " + result.code], stop: false };
  }
  if (name === "UPDATE") {
    const id = lexer.parseIntStrict(args[0]);
    const value = lexer.parseIntStrict(args[2]);
    if (id === null || value === null) {
      return { lines: errorLine("SYNTAX"), stop: false };
    }
    const result = engine.update(id, args[1], value);
    return { lines: [result.ok ? result.message : "ERR " + result.code], stop: false };
  }
  if (name === "REMOVE") {
    const id = lexer.parseIntStrict(args[0]);
    if (id === null) return { lines: errorLine("SYNTAX"), stop: false };
    const result = engine.remove(id);
    return { lines: [result.ok ? result.message : "ERR " + result.code], stop: false };
  }
  if (name === "ROLLBACK") {
    const steps = args.length === 0 ? 1 : lexer.parseIntStrict(args[0]);
    if (steps === null) return { lines: errorLine("SYNTAX"), stop: false };
    const result = engine.rollback(steps);
    return { lines: [result.ok ? result.message : "ERR " + result.code], stop: false };
  }
  if (name === "FILTER") {
    if (!domain.validateKind(args[0])) return { lines: errorLine("ARG"), stop: false };
    const limit = args.length === 1 ? 512 : lexer.parseIntStrict(args[1]);
    if (limit === null) return { lines: errorLine("SYNTAX"), stop: false };
    if (limit < 1 || limit > 512) return { lines: errorLine("ARG"), stop: false };
    const found = search.filterByKind(engine.repo, args[0], limit);
    return { lines: ["COUNT " + found.total].concat(found.lines), stop: false };
  }
  if (name === "LEADERBOARD") {
    const count = lexer.parseIntStrict(args[0]);
    if (count === null) return { lines: errorLine("SYNTAX"), stop: false };
    if (count < 1 || count > 512) return { lines: errorLine("ARG"), stop: false };
    const ranked = search.selectLeaderboard(engine.repo, count);
    return { lines: ["TOP " + ranked.selected].concat(ranked.lines), stop: false };
  }
  if (name === "REPORT") {
    return { lines: [metrics.renderReport(engine.repo)], stop: false };
  }
  if (name === "INSPECT") {
    const id = lexer.parseIntStrict(args[0]);
    if (id === null) return { lines: errorLine("SYNTAX"), stop: false };
    const shape = engine.repo.find(id);
    if (shape === undefined) return { lines: errorLine("NOT_FOUND"), stop: false };
    return { lines: [domain.shapeLine(shape)], stop: false };
  }
  return { lines: errorLine("UNKNOWN_CMD"), stop: false };
}

function run() {
  const source = fs.readFileSync(0, "utf8");
  const output = [];
  const engine = ops.createOperationEngine();
  for (const line of source.split(/\r?\n/)) {
    const decoded = lexer.decode(line);
    if (decoded === null) {
      output.push("ERR SYNTAX");
      continue;
    }
    if (decoded.name.length === 0) continue;
    const result = handleCommand(engine, decoded.name, decoded.args);
    output.push(...result.lines);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

module.exports = { handleCommand, run };
if (require.main === module) run();
