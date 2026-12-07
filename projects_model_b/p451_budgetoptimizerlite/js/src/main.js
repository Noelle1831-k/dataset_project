"use strict";

const fs = require("fs");

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");

function handleFilter(engine, args) {
  if (!domain.isMode(args[0])) {
    return [metrics.errBadArg("mode")];
  }
  let low = 0;
  let high = lexer.MAX_BPS;
  if (args.length >= 2) {
    const decoded = lexer.decodeInt(args[1], 0, lexer.MAX_BPS);
    if (!decoded.ok) {
      return [metrics.errBadArg("min_bps")];
    }
    low = decoded.value;
  }
  if (args.length === 3) {
    const decoded = lexer.decodeInt(args[2], 0, lexer.MAX_BPS);
    if (!decoded.ok) {
      return [metrics.errBadArg("max_bps")];
    }
    high = decoded.value;
  }
  if (low > high) {
    return [metrics.errBadArg("range")];
  }
  const rows = search.filterEnvelopes(engine.registry.items(), args[0], low, high);
  const lines = [`OK FILTER mode=${args[0]} min=${low} max=${high} count=${rows.length}`];
  rows.forEach((env) => {
    lines.push(`ROW id=${env.ident} limit=${env.limit} spent=${env.spent} ` +
      `util=${domain.utilBps(env)} status=${domain.statusOf(env)}`);
  });
  return lines;
}

function handleRollback(engine, args) {
  const decoded = lexer.decodeInt(args[0], 1, 1000);
  if (!decoded.ok) {
    return [metrics.errBadArg("steps")];
  }
  const result = engine.journal.rollback(decoded.value);
  if (!result.ok) {
    return [`ERR ROLLBACK_RANGE ${decoded.value}`];
  }
  engine.registry.load(result.envelopes);
  engine.alerts = result.alerts;
  return [`OK ROLLBACK steps=${decoded.value} envelopes=${result.envelopes.length} ` +
    `depth=${engine.journal.depth()}`];
}

function dispatch(engine, head, args) {
  if (!lexer.isKnown(head)) {
    return { lines: [metrics.errUnknown(head)], stop: false };
  }
  if (!lexer.arityOk(head, args.length)) {
    return { lines: [metrics.errSyntax(lexer.USAGE[head])], stop: false };
  }
  if (head === "REGISTER") {
    return { lines: engine.register(args[0], args[1]), stop: false };
  }
  if (head === "SPEND") {
    return { lines: engine.spend(args[0], args[1]), stop: false };
  }
  if (head === "ADJUST") {
    return { lines: engine.adjust(args[0], args[1]), stop: false };
  }
  if (head === "REMOVE") {
    return { lines: engine.remove(args[0]), stop: false };
  }
  if (head === "ROLLBACK") {
    return { lines: handleRollback(engine, args), stop: false };
  }
  if (head === "FILTER") {
    return { lines: handleFilter(engine, args), stop: false };
  }
  if (head === "REPORT") {
    return { lines: metrics.buildReport(engine.registry, engine.alerts), stop: false };
  }
  return { lines: [], stop: true };
}

function run(input) {
  const engine = createEngine(createRegistry(), createJournal());
  const raw = input.split("\n");
  for (let index = 0; index < raw.length; index += 1) {
    const tokens = lexer.splitTokens(raw[index]);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(engine, tokens[0], tokens.slice(1));
    if (result.lines.length > 0) {
      process.stdout.write(result.lines.join("\n") + "\n");
    }
    if (result.stop) {
      break;
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

process.exit(main());
