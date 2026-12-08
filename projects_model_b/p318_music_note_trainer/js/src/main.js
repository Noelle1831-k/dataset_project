"use strict";

const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");

const MODES = ["NOTE", "INTERVAL"];

function cmdRegister(context, args) {
  if (MODES.indexOf(args.mode) < 0) {
    throw lexer.fail("ARG");
  }
  return context.engine.register(lexer.decodeId(args.id), domain.modeCode(args.mode),
    lexer.decodeInt(args.level, 1, 5), lexer.decodeInt(args.seed, 0, 9999));
}

function cmdAnswer(context, args) {
  return context.engine.answer(lexer.decodeId(args.id), lexer.decodeInt(args.value, 1, 12),
    lexer.decodeInt(args.latency, 0, 60000));
}

function cmdInspect(context, args) {
  const exercise = context.registry.get(lexer.decodeId(args.id));
  if (!exercise) {
    throw lexer.fail("NOT_FOUND");
  }
  return [metrics.inspectLine(exercise)];
}

function cmdFilter(context, args) {
  if (["ALL", "NOTE", "INTERVAL"].indexOf(args.mode) < 0) {
    throw lexer.fail("ARG");
  }
  const low = lexer.decodeInt(args.min_level, 1, 5);
  const high = lexer.decodeInt(args.max_level, 1, 5);
  const hits = search.filterExercises(context.registry, args.mode, low, high);
  const lines = ["OK FILTER count=" + hits.length + " mode=" + args.mode +
    " min_level=" + low + " max_level=" + high];
  hits.forEach((exercise) => lines.push(metrics.itemLine(exercise)));
  return lines;
}

function cmdLeaderboard(context, args) {
  if (search.METRIC_NAMES.indexOf(args.by) < 0) {
    throw lexer.fail("ARG");
  }
  const rows = search.leaderboard(context.registry, lexer.decodeInt(args.k, 1, 10), args.by);
  const lines = ["OK LEADERBOARD by=" + args.by + " count=" + rows.length];
  rows.forEach((row, index) => lines.push(metrics.rankLine(index + 1, row)));
  return lines;
}

function cmdRollback(context, args) {
  return context.engine.rollback(lexer.decodeInt(args.n, 1, 50));
}

function cmdReport(context) {
  return [metrics.reportLine(context.registry)];
}

const COMMANDS = {
  REGISTER: { required: ["id", "mode", "level", "seed"], handler: cmdRegister },
  ANSWER: { required: ["id", "value", "latency"], handler: cmdAnswer },
  INSPECT: { required: ["id"], handler: cmdInspect },
  FILTER: { required: ["mode", "min_level", "max_level"], handler: cmdFilter },
  LEADERBOARD: { required: ["k", "by"], handler: cmdLeaderboard },
  ROLLBACK: { required: ["n"], handler: cmdRollback },
  REPORT: { required: [], handler: cmdReport }
};

function handleLine(context, line) {
  const tokens = lexer.tokenize(line);
  const name = tokens[0];
  if (name === "EXIT" || name === "QUIT") {
    if (tokens.length !== 1) {
      throw lexer.fail("SYNTAX");
    }
    return { ok: true, lines: ["OK EXIT"], stop: true };
  }
  const entry = COMMANDS[name];
  if (!entry) {
    throw lexer.fail("UNKNOWN_CMD");
  }
  const args = lexer.parseArgs(tokens.slice(1), entry.required, []);
  return { ok: true, lines: entry.handler(context, args), stop: false };
}

function evaluate(context, line) {
  try {
    return handleLine(context, line.trim());
  } catch (error) {
    if (error && error.code) {
      return { ok: false, code: error.code, lines: [], stop: false };
    }
    throw error;
  }
}

function run(text) {
  const context = {
    registry: createRegistry(),
    journal: createJournal(),
    engine: null
  };
  context.engine = createOperationEngine(context.registry, context.journal);
  let stop = false;
  for (const rawLine of text.split("\n")) {
    if (stop) {
      break;
    }
    const line = rawLine.trim();
    if (line.length === 0) {
      continue;
    }
    const result = evaluate(context, line);
    if (!result.ok) {
      console.log("ERR " + result.code);
      continue;
    }
    result.lines.forEach((out) => console.log(out));
    if (result.stop) {
      stop = true;
    }
  }
  return 0;
}

const input = fs.readFileSync(0, "utf8");
run(input);
