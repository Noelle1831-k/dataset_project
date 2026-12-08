"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const search = require("./search");
const { renderReport } = require("./metrics");
const { createEngine } = require("./ops");

const FILTER_KEYS = ["min_hp", "status", "sort", "limit"];

function fail(code) {
  return { ok: false, lines: ["ERR " + code], stop: false };
}

function handleFilter(engine, args) {
  if (engine.getState() === null) {
    return fail("NO_RUN");
  }
  if (!lexer.exactly(args, [], FILTER_KEYS)) {
    return fail("BAD_ARG");
  }
  const spec = search.parseFilter(args);
  if (spec === null) {
    return fail("BAD_ARG");
  }
  const picked = search.select(engine.registry, spec);
  const lines = ["FILTER count=" + picked.length];
  for (const enemy of picked) {
    lines.push("ENEMY id=" + enemy.id + " name=" + enemy.name + " hp=" + enemy.hp +
      " max=" + enemy.max_hp + " def=" + enemy.def + " alive=" + (enemy.alive ? 1 : 0) +
      " dmg=" + enemy.damage);
  }
  return { ok: true, lines, stop: false };
}

function handleReport(engine, args) {
  if (engine.getState() === null) {
    return fail("NO_RUN");
  }
  if (Object.keys(args).length > 0) {
    return fail("BAD_ARG");
  }
  const ranked = search.leaderboard(engine.registry, 3);
  return { ok: true, lines: renderReport(engine.getState(), engine.registry, ranked), stop: false };
}

function dispatch(engine, command, args) {
  if (command === "INIT") {
    return engine.handleInit(args);
  }
  if (command === "ENGAGE") {
    return engine.handleEngage(args);
  }
  if (command === "UPGRADE") {
    return engine.handleUpgrade(args);
  }
  if (command === "ROLLBACK") {
    return engine.handleRollback(args);
  }
  if (command === "FILTER") {
    return handleFilter(engine, args);
  }
  if (command === "REPORT") {
    return handleReport(engine, args);
  }
  return fail("UNKNOWN_CMD");
}

function main() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  const output = [];
  let stopped = false;
  for (const raw of input.split("\n")) {
    if (stopped) {
      break;
    }
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const parsed = lexer.splitCommand(line);
    if (parsed.error !== null) {
      output.push("ERR BAD_SYNTAX");
      continue;
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      const state = engine.getState();
      const score = state === null ? 0 : state.score;
      const kills = state === null ? 0 : state.kills;
      output.push("BYE score=" + score + " kills=" + kills);
      stopped = true;
      continue;
    }
    const result = dispatch(engine, parsed.command, parsed.args);
    for (const text of result.lines) {
      output.push(text);
    }
    if (result.stop) {
      stopped = true;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
