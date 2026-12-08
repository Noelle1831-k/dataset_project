"use strict";

const fs = require("fs");
const lex = require("./lexer");
const dom = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { QUERY_KEYS, buildCriteria, runQuery } = require("./search");
const { scoreLine, queryLines, computeStats } = require("./metrics");

function dispatch(command, tokens, engine) {
  if (command === "INIT") {
    const fields = lex.decodeFields(tokens, dom.INIT_KEYS);
    const result = engine.init(fields);
    return { lines: result.code === "OK" ? [`OK INIT ${result.challenge.cid}`] : [`ERR ${result.code}`], stop: false };
  }
  if (command === "MOVE") {
    const fields = lex.decodeFields(tokens, ["id", "points", "cost"]);
    const result = engine.move(fields);
    if (result.code !== "OK") return { lines: [`ERR ${result.code}`], stop: false };
    const challenge = result.challenge;
    return { lines: [`OK MOVE ${challenge.cid} status=${challenge.status} score=${challenge.score} ` +
      `energy=${challenge.energy} moves=${challenge.moves}`], stop: false };
  }
  if (command === "UNDO") {
    const fields = lex.decodeFields(tokens, ["id"]);
    const result = engine.undo(fields);
    if (result.code !== "OK") return { lines: [`ERR ${result.code}`], stop: false };
    const challenge = result.challenge;
    return { lines: [`OK UNDO ${challenge.cid} status=${challenge.status} score=${challenge.score} ` +
      `energy=${challenge.energy} moves=${challenge.moves}`], stop: false };
  }
  if (command === "SCORE") {
    const fields = lex.decodeFields(tokens, ["id"]);
    if (fields === null || !("id" in fields)) return { lines: ["ERR BAD_ARG"], stop: false };
    const challenge = engine.registry.get(fields.id);
    if (challenge === undefined) return { lines: ["ERR NOT_FOUND"], stop: false };
    return { lines: [scoreLine(challenge)], stop: false };
  }
  if (command === "QUERY") {
    const fields = lex.decodeFields(tokens, QUERY_KEYS);
    const criteria = buildCriteria(fields);
    if (criteria === null) return { lines: ["ERR BAD_ARG"], stop: false };
    return { lines: queryLines(runQuery(engine.registry.all(), criteria)), stop: false };
  }
  if (command === "STATS") {
    if (tokens.length > 0) return { lines: ["ERR BAD_ARG"], stop: false };
    return { lines: [computeStats(engine.registry)], stop: false };
  }
  return { lines: ["ERR UNKNOWN"], stop: false };
}

function run() {
  const registry = createRegistry();
  const engine = createOperationEngine(registry, createJournal());
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  for (const raw of input.split(/\r?\n/)) {
    const tokens = lex.tokenize(raw);
    if (tokens.length === 0) continue;
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
      if (tokens.length > 1) {
        output.push("ERR BAD_ARG");
        continue;
      }
      break;
    }
    const result = dispatch(command, tokens.slice(1), engine);
    output.push(...result.lines);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

run();
