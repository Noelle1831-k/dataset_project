"use strict";

const fs = require("fs");
const { decodeCategory, decodeId, parseInteger, tokenize } = require("./lexer");
const { createEngine } = require("./ops");
const { filterPieces, leaderboardRows, stateNameAllowed } = require("./search");
const { pieceLine, rankLine, summaryLines } = require("./metrics");

function sameKeys(fields, allowed) {
  const keys = Object.keys(fields);
  return keys.length === allowed.length && allowed.every((key) => Object.prototype.hasOwnProperty.call(fields, key));
}

function inspectCommand(registry, fields) {
  const keys = Object.keys(fields);
  if (keys.length === 0) return summaryLines(registry);
  if (sameKeys(fields, ["id"])) {
    const id = decodeId(fields);
    if (id.error) return ["ERR ARG"];
    const piece = registry.find(id.value);
    return piece === undefined ? ["ERR NOT_FOUND"] : [pieceLine(piece)];
  }
  if (!keys.every((key) => key === "cat" || key === "state")) return ["ERR SYNTAX"];
  let cat = null;
  if (Object.prototype.hasOwnProperty.call(fields, "cat")) {
    const decoded = decodeCategory(fields);
    if (decoded.error) return ["ERR ARG"];
    cat = decoded.value;
  }
  const state = Object.prototype.hasOwnProperty.call(fields, "state") ? fields.state : null;
  if (state !== null && !stateNameAllowed(state)) return ["ERR ARG"];
  const found = filterPieces(registry, cat, state);
  return found.length === 0 ? ["NONE"] : found.map(pieceLine);
}

function runSession(lines) {
  const engine = createEngine();
  const output = [];
  for (const raw of lines) {
    if (!raw.trim()) continue;
    const parsed = tokenize(raw);
    if (parsed.error !== null) {
      output.push(`ERR ${parsed.error}`);
      continue;
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") break;
    const handled = engine.handle(parsed.command, parsed.fields);
    if (handled !== null) {
      output.push(...handled);
    } else if (parsed.command === "INSPECT") {
      output.push(...inspectCommand(engine.registry, parsed.fields));
    } else if (parsed.command === "LEADERBOARD") {
      if (!sameKeys(parsed.fields, ["n"])) {
        output.push("ERR SYNTAX");
      } else {
        const limit = parseInteger(parsed.fields.n, 1, 100);
        if (limit === null) output.push("ERR ARG");
        else if (engine.registry.size() === 0) output.push("ERR EMPTY");
        else leaderboardRows(engine.registry, limit).forEach((row, index) => output.push(rankLine(index + 1, row)));
      }
    } else {
      output.push("ERR SYNTAX");
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const result = runSession(input.split(/\r?\n/));
  if (result.length > 0) process.stdout.write(`${result.join("\n")}\n`);
}

main();
module.exports = { runSession, inspectCommand, sameKeys };
