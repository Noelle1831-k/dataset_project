"use strict";

const fs = require("fs");
const domain = require("./domain");
const journal = require("./journal");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const registry = require("./registry");
const search = require("./search");

function finish(result) {
  return { lines: result.lines, stop: false };
}

function handleLeaderboard(engine, fields) {
  const unknown = lexer.rejectUnknown(fields, ["k", "min"]);
  if (unknown) return ["ERR " + unknown];
  const limit = ops.fieldInt(fields, "k", domain.TOPK_MIN, domain.TOPK_MAX);
  if (!limit.ok) return ["ERR " + limit.err];
  let floor = 0;
  if (Object.prototype.hasOwnProperty.call(fields, "min")) {
    const decoded = lexer.decodeRange(fields.min, domain.DAMAGE_MIN, domain.DAMAGE_MAX);
    if (!decoded.ok) return ["ERR " + decoded.err];
    floor = decoded.value;
  }
  const heroes = search.topHeroes(engine.registry, limit.value, floor);
  return metrics.renderLeaderboard(heroes);
}

function handleReport(engine, fields) {
  const unknown = lexer.rejectUnknown(fields, ["vid"]);
  if (unknown) return ["ERR " + unknown];
  if (!Object.prototype.hasOwnProperty.call(fields, "vid")) {
    return [metrics.renderReport(engine.registry, engine.journal)];
  }
  const vid = fields.vid;
  if (!lexer.validId(vid)) return ["ERR SYNTAX"];
  const villain = engine.registry.getVillain(vid);
  if (villain === undefined) return ["ERR NO_VILLAIN"];
  return [metrics.renderVillain(villain)];
}

function dispatch(engine, rawLine) {
  const tokens = lexer.splitTokens(rawLine);
  if (tokens.length === 0) return { lines: [], stop: false };
  const command = tokens[0];
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  const decoded = lexer.decodeKv(tokens.slice(1));
  if (!decoded.ok) return { lines: ["ERR " + decoded.err], stop: false };
  const fields = decoded.fields;
  if (command === "ROSTER") return finish(engine.roster(fields));
  if (command === "SUMMON") return finish(engine.summon(fields));
  if (command === "STRIKE") return finish(engine.strike(fields));
  if (command === "ROLLBACK") return finish(engine.rollback(fields));
  if (command === "LEADERBOARD") return { lines: handleLeaderboard(engine, fields), stop: false };
  if (command === "REPORT") return { lines: handleReport(engine, fields), stop: false };
  return { lines: ["ERR CMD"], stop: false };
}

function run() {
  const raw = fs.readFileSync(0, "utf8");
  const lines = raw.split("\n");
  const engine = ops.createEngine(registry.createRegistry(), journal.createJournal());
  for (let i = 0; i < lines.length; i += 1) {
    const result = dispatch(engine, lines[i]);
    for (const output of result.lines) process.stdout.write(output + "\n");
    if (result.stop) break;
  }
  return 0;
}

process.exit(run());
