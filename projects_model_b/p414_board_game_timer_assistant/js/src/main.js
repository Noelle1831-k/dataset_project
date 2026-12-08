"use strict";

const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const { createEngine } = require("./ops");

const ID_LIMIT = 16;
const PHASE_LIMIT = 12;

function dispatch(engine, cmd, pairs) {
  if (cmd === "EXIT" || cmd === "QUIT") {
    lexer.checkKeys(pairs, [], []);
    return { lines: [`BYE timers=${engine.registry.size()}`], stop: true };
  }
  if (cmd === "REGISTER") {
    const order = ["id", "phase", "turns", "budget", "alert"];
    lexer.checkKeys(pairs, order, order);
    const ident = lexer.parseName(pairs, "id", ID_LIMIT);
    const phase = lexer.parseName(pairs, "phase", PHASE_LIMIT);
    const turns = lexer.parseIntArg(pairs, "turns", 1, 99);
    const budget = lexer.parseIntArg(pairs, "budget", 1, 86400);
    const alert = lexer.parseIntArg(pairs, "alert", 1, budget);
    return { lines: engine.register(ident, phase, turns, budget, alert), stop: false };
  }
  if (cmd === "TICK") {
    lexer.checkKeys(pairs, ["id", "sec"], ["id", "sec"]);
    const ident = lexer.parseName(pairs, "id", ID_LIMIT);
    const seconds = lexer.parseIntArg(pairs, "sec", 1, 86400);
    return { lines: engine.tick(ident, seconds), stop: false };
  }
  if (cmd === "HOLD") {
    lexer.checkKeys(pairs, ["id"], ["id"]);
    return { lines: engine.hold(lexer.parseName(pairs, "id", ID_LIMIT)), stop: false };
  }
  if (cmd === "RESUME") {
    lexer.checkKeys(pairs, ["id"], ["id"]);
    return { lines: engine.resume(lexer.parseName(pairs, "id", ID_LIMIT)), stop: false };
  }
  if (cmd === "NEXT") {
    lexer.checkKeys(pairs, ["id"], ["id"]);
    return { lines: engine.nextTurn(lexer.parseName(pairs, "id", ID_LIMIT)), stop: false };
  }
  if (cmd === "ROLLBACK") {
    lexer.checkKeys(pairs, ["n"], ["n"]);
    return { lines: engine.rollback(lexer.parseIntArg(pairs, "n", 1, 10000)), stop: false };
  }
  if (cmd === "FILTER") {
    lexer.checkKeys(pairs, ["phase", "state", "alert"], []);
    let phase = null;
    if ("phase" in pairs) {
      phase = lexer.parseName(pairs, "phase", PHASE_LIMIT);
    }
    let state = null;
    if ("state" in pairs) {
      state = pairs.state.toUpperCase();
      if (!domain.STATES.includes(state)) {
        throw new lexer.LexError("ARG", `state=${pairs.state}`);
      }
    }
    let band = null;
    if ("alert" in pairs) {
      band = pairs.alert.toLowerCase();
      if (band !== "yes" && band !== "no") {
        throw new lexer.LexError("ARG", `alert=${pairs.alert}`);
      }
    }
    return { lines: engine.filter(phase, state, band), stop: false };
  }
  if (cmd === "RANK") {
    lexer.checkKeys(pairs, ["k", "phase"], []);
    const limit = ("k" in pairs) ? lexer.parseIntArg(pairs, "k", 1, 50) : 10;
    let phase = null;
    if ("phase" in pairs) {
      phase = lexer.parseName(pairs, "phase", PHASE_LIMIT);
    }
    return { lines: engine.rank(limit, phase), stop: false };
  }
  if (cmd === "REPORT") {
    lexer.checkKeys(pairs, ["id"], ["id"]);
    return { lines: engine.report(lexer.parseName(pairs, "id", ID_LIMIT)), stop: false };
  }
  if (cmd === "STATS") {
    lexer.checkKeys(pairs, [], []);
    return { lines: engine.stats(), stop: false };
  }
  throw new lexer.LexError("SYNTAX", `cmd=${cmd}`);
}

function run(input) {
  const engine = createEngine();
  const source = input.split(/\r?\n/);
  const output = [];
  let stop = false;
  for (const raw of source) {
    if (stop) {
      break;
    }
    const line = lexer.cleanLine(raw);
    if (line === null) {
      continue;
    }
    try {
      const parsed = lexer.tokenize(line);
      const result = dispatch(engine, parsed.cmd, parsed.pairs);
      output.push(...result.lines);
      stop = result.stop;
    } catch (err) {
      if (!(err instanceof lexer.LexError)) {
        throw err;
      }
      let text = `ERR ${err.code}`;
      if (err.detail) {
        text += ` ${err.detail}`;
      }
      output.push(text);
    }
  }
  return output;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const output = run(input);
  if (output.length > 0) {
    process.stdout.write(`${output.join("\n")}\n`);
  }
  return 0;
}

main();
