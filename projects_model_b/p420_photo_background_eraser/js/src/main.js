"use strict";

const fs = require("fs");
const {
  LexError,
  decodeColor,
  decodeId,
  decodeInt,
  parseLine,
  requireArgs,
} = require("./lexer");
const { createRegistry } = require("./registry");
const { createOperations } = require("./ops");
const { evaluateLeaderboard } = require("./search");
const {
  createLine,
  eraseLine,
  inspectLine,
  leaderboardHeader,
  leaderboardRow,
  replaceLine,
  restoreLine,
  rollbackLine,
} = require("./metrics");

function createCli(registry, engine) {
  function create(args) {
    const values = requireArgs(args, ["id", "w", "h", "bg"]);
    const image = engine.create(
      decodeId(values[0]),
      decodeInt(values[1], 1),
      decodeInt(values[2], 1),
      decodeColor(values[3])
    );
    return [createLine(image)];
  }

  function rectangle(args, shouldErase) {
    const values = requireArgs(args, ["id", "x", "y", "w", "h"]);
    const decoded = values.map((value, index) =>
      index === 0 ? decodeId(value) : decodeInt(value)
    );
    if (shouldErase) {
      const result = engine.erase(...decoded);
      return [eraseLine(result.image, result.added)];
    }
    const result = engine.restore(...decoded);
    return [restoreLine(result.image, result.removed)];
  }

  function replace(args) {
    const values = requireArgs(args, ["id", "bg"]);
    const image = engine.replace(decodeId(values[0]), decodeColor(values[1]));
    return [replaceLine(image)];
  }

  function rollback(args) {
    const values = requireArgs(args, ["id", "steps"]);
    const steps = decodeInt(values[1], 1);
    const result = engine.rollback(decodeId(values[0]), steps);
    return [rollbackLine(result.image, steps, result.revisions.oldRevision)];
  }

  function inspect(args) {
    const imageId = decodeId(requireArgs(args, ["id"])[0]);
    return [inspectLine(engine.lookup(imageId))];
  }

  function leaderboard(args) {
    const allowed = ["metric", "top", "state"];
    if (Object.keys(args).some((key) => !allowed.includes(key))) {
      throw new LexError("BAD_ARG");
    }
    const metric = (args.metric || "coverage").toLowerCase();
    const state = (args.state || "all").toLowerCase();
    const top = decodeInt(args.top || "5", 1, 100);
    const metrics = ["coverage", "erased", "id"];
    const states = ["all", "untouched", "editing", "ready"];
    if (!metrics.includes(metric) || !states.includes(state)) {
      throw new LexError("BAD_ARG");
    }
    const result = evaluateLeaderboard(registry, state, metric, top);
    const lines = [leaderboardHeader(result.matched, result.rows.length)];
    result.rows.forEach((image, index) => {
      lines.push(leaderboardRow(index + 1, image));
    });
    return lines;
  }

  function dispatch(command, args) {
    if (command === "EXIT" || command === "QUIT") {
      if (Object.keys(args).length !== 0) {
        throw new LexError("BAD_ARG");
      }
      return { lines: [], stop: true };
    }
    const handlers = {
      CREATE: create,
      ERASE: (values) => rectangle(values, true),
      RESTORE: (values) => rectangle(values, false),
      REPLACE: replace,
      ROLLBACK: rollback,
      INSPECT: inspect,
      LEADERBOARD: leaderboard,
    };
    if (!Object.prototype.hasOwnProperty.call(handlers, command)) {
      throw new LexError("UNKNOWN_COMMAND");
    }
    return { lines: handlers[command](args), stop: false };
  }

  return { dispatch };
}

function run(text) {
  const registry = createRegistry();
  const engine = createOperations(registry);
  const cli = createCli(registry, engine);
  const output = [];
  const lines = text.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    if (lines[index].trim() === "") {
      continue;
    }
    try {
      const parsed = parseLine(lines[index]);
      const result = cli.dispatch(parsed.command, parsed.args);
      result.lines.forEach((line) => output.push(line));
      if (result.stop) {
        break;
      }
    } catch (error) {
      output.push(`ERR ${error instanceof LexError ? error.code : "INTERNAL"}`);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

function main() {
  return run(fs.readFileSync(0, "utf8"));
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { createCli, run, main };
