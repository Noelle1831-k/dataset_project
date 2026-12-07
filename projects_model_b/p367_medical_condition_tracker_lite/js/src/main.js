"use strict";

const fs = require("fs");
const { MAX_JOURNAL } = require("./journal");
const { boundedInt, expectArgs, tokenizeLine, validIdentifier } = require("./lexer");
const { reportAll, reportCondition } = require("./metrics");
const { createEngine } = require("./ops");
const { renderFilter } = require("./search");

function handle(engine, parsed, output) {
  const command = parsed.command;
  if (command === "EXIT" || command === "QUIT" || command === "EOF") {
    if (parsed.tokens.length === 1) {
      return false;
    }
    output.push("ERR SYNTAX");
    return true;
  }
  if (command === "REGISTER") {
    if (!expectArgs(parsed, 4)) {
      output.push("ERR SYNTAX");
    } else if (!validIdentifier(parsed.tokens[1], 16) || !validIdentifier(parsed.tokens[2], 24)) {
      output.push("ERR ARG");
    } else {
      const severity = boundedInt(parsed.tokens[3], 1, 10);
      const duration = boundedInt(parsed.tokens[4], 0, 3650);
      if (severity === null || duration === null) {
        output.push("ERR RANGE");
      } else {
        output.push(...engine.register(parsed.tokens[1], parsed.tokens[2], severity, duration).lines);
      }
    }
  } else if (command === "UPDATE") {
    if (!expectArgs(parsed, 3)) {
      output.push("ERR SYNTAX");
    } else if (!validIdentifier(parsed.tokens[1], 16)) {
      output.push("ERR ARG");
    } else {
      const severity = boundedInt(parsed.tokens[2], 1, 10);
      const duration = boundedInt(parsed.tokens[3], 0, 3650);
      if (severity === null || duration === null) {
        output.push("ERR RANGE");
      } else {
        output.push(...engine.update(parsed.tokens[1], severity, duration).lines);
      }
    }
  } else if (command === "LOG") {
    if (!expectArgs(parsed, 4)) {
      output.push("ERR SYNTAX");
    } else if (!validIdentifier(parsed.tokens[1], 16) || !validIdentifier(parsed.tokens[2], 16)) {
      output.push("ERR ARG");
    } else {
      const severity = boundedInt(parsed.tokens[3], 1, 10);
      const minutes = boundedInt(parsed.tokens[4], 0, 1440);
      if (severity === null || minutes === null) {
        output.push("ERR RANGE");
      } else {
        output.push(...engine.log(parsed.tokens[1], parsed.tokens[2], severity, minutes).lines);
      }
    }
  } else if (command === "REMOVE") {
    if (!expectArgs(parsed, 1)) {
      output.push("ERR SYNTAX");
    } else if (!validIdentifier(parsed.tokens[1], 16)) {
      output.push("ERR ARG");
    } else {
      output.push(...engine.remove(parsed.tokens[1]).lines);
    }
  } else if (command === "ROLLBACK") {
    const steps = expectArgs(parsed, 1) ? boundedInt(parsed.tokens[1], 1, MAX_JOURNAL) : null;
    if (!expectArgs(parsed, 1)) {
      output.push("ERR SYNTAX");
    } else if (steps === null) {
      output.push("ERR ARG");
    } else {
      output.push(...engine.rollback(steps).lines);
    }
  } else if (command === "FILTER") {
    if (!expectArgs(parsed, 2)) {
      output.push("ERR SYNTAX");
    } else {
      const minSeverity = boundedInt(parsed.tokens[1], 0, 10);
      const minDuration = boundedInt(parsed.tokens[2], 0, 3650);
      if (minSeverity === null || minDuration === null) {
        output.push("ERR ARG");
      } else {
        output.push(...renderFilter(engine.registry.allRecords(), minSeverity, minDuration));
      }
    }
  } else if (command === "REPORT") {
    if (!expectArgs(parsed, 1)) {
      output.push("ERR SYNTAX");
    } else if (parsed.tokens[1].toUpperCase() === "ALL") {
      output.push(...reportAll(engine.registry));
    } else if (!validIdentifier(parsed.tokens[1], 16)) {
      output.push("ERR ARG");
    } else {
      const record = engine.registry.get(parsed.tokens[1]);
      output.push(...(record === undefined ? ["ERR NOT_FOUND"] : reportCondition(record)));
    }
  } else {
    output.push("ERR UNKNOWN_COMMAND");
  }
  return true;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createEngine();
  const output = [];
  const lines = input.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const parsed = tokenizeLine(lines[index]);
    if (parsed === null) {
      continue;
    }
    if (!handle(engine, parsed, output)) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
