"use strict";

const fs = require("fs");
const {
  makeError, tokenize, decodeId, decodeName, decodeGroup, decodeInt,
  decodeMethod, optionalInt, requireArg, rejectUnknown,
} = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const {
  correlateBasis, formatCorrelation, formatReport, renderRankings,
} = require("./metrics");
const { rankCandidates } = require("./search");

function registerCommand(args, engine) {
  rejectUnknown(args, ["id", "name", "group"]);
  const ident = decodeId(requireArg(args, "id"));
  const name = decodeName(requireArg(args, "name"));
  let group = "X";
  if (Object.prototype.hasOwnProperty.call(args, "group")) {
    group = decodeGroup(args.group);
  }
  return [engine.register(ident, name, group)];
}

function appendCommand(args, engine) {
  rejectUnknown(args, ["id", "value"]);
  const ident = decodeId(requireArg(args, "id"));
  const value = decodeInt(requireArg(args, "value"), -1000, 1000);
  return [engine.append(ident, value)];
}

function updateCommand(args, engine) {
  rejectUnknown(args, ["id", "index", "value"]);
  const ident = decodeId(requireArg(args, "id"));
  const index = decodeInt(requireArg(args, "index"), 0, 63);
  const value = decodeInt(requireArg(args, "value"), -1000, 1000);
  return [engine.update(ident, index, value)];
}

function removeCommand(args, engine) {
  rejectUnknown(args, ["id"]);
  return [engine.remove(decodeId(requireArg(args, "id")))];
}

function rollbackCommand(args, engine) {
  rejectUnknown(args, ["steps"]);
  const steps = optionalInt(args, "steps", 1, 1, 8);
  return [engine.rollback(steps)];
}

function correlateCommand(args, engine) {
  rejectUnknown(args, ["a", "b", "method"]);
  const left = engine.repository.get(decodeId(requireArg(args, "a")));
  const right = engine.repository.get(decodeId(requireArg(args, "b")));
  const method = decodeMethod(requireArg(args, "method"));
  if (left === undefined || right === undefined) {
    throw makeError("NOT_FOUND", "unknown correlation operand");
  }
  if (left.ident === right.ident) {
    throw makeError("SELF", "correlation requires distinct series");
  }
  const coeff = correlateBasis(left.samples, right.samples, method);
  return [formatCorrelation(left, right, method, coeff)];
}

function rankCommand(args, engine) {
  rejectUnknown(args, ["anchor", "method", "top", "group"]);
  const anchor = engine.repository.get(decodeId(requireArg(args, "anchor")));
  const method = decodeMethod(requireArg(args, "method"));
  const top = decodeInt(requireArg(args, "top"), 1, 10);
  let group;
  if (Object.prototype.hasOwnProperty.call(args, "group")) {
    group = decodeGroup(args.group);
  }
  if (anchor === undefined) {
    throw makeError("NOT_FOUND", "unknown anchor");
  }
  const rows = rankCandidates(engine.repository, anchor, method, top, group);
  return renderRankings(anchor, method, rows);
}

function reportCommand(args, engine) {
  rejectUnknown(args, ["id"]);
  const series = engine.repository.get(decodeId(requireArg(args, "id")));
  if (series === undefined) {
    throw makeError("NOT_FOUND", "unknown report id");
  }
  return [formatReport(series)];
}

function dispatch(command, args, engine) {
  if (command === "EXIT" || command === "QUIT") {
    return { ok: true, lines: [], stop: true };
  }
  let lines;
  if (command === "REGISTER") {
    lines = registerCommand(args, engine);
  } else if (command === "APPEND") {
    lines = appendCommand(args, engine);
  } else if (command === "UPDATE") {
    lines = updateCommand(args, engine);
  } else if (command === "REMOVE") {
    lines = removeCommand(args, engine);
  } else if (command === "ROLLBACK") {
    lines = rollbackCommand(args, engine);
  } else if (command === "CORRELATE") {
    lines = correlateCommand(args, engine);
  } else if (command === "RANK") {
    lines = rankCommand(args, engine);
  } else if (command === "REPORT") {
    lines = reportCommand(args, engine);
  } else {
    throw makeError("CMD", "unknown command");
  }
  return { ok: true, lines, stop: false };
}

function handleLine(line, engine) {
  try {
    const parsed = tokenize(line);
    return dispatch(parsed.command, parsed.args, engine);
  } catch (error) {
    if (error && typeof error.code === "string") {
      return { ok: false, lines: ["ERR " + error.code], stop: false };
    }
    return { ok: false, lines: ["ERR INTERNAL"], stop: false };
  }
}

function runSession(input, write) {
  const repository = createRegistry();
  const engine = createOperationEngine(repository, createJournal());
  const output = [];
  const lines = input.split("\n");
  for (const line of lines) {
    if (line.trim() === "") {
      continue;
    }
    const result = handleLine(line, engine);
    for (const item of result.lines) {
      output.push(item + "\n");
    }
    if (result.stop) {
      break;
    }
  }
  write(output.join(""));
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  runSession(input, (text) => process.stdout.write(text));
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, handleLine, runSession };
