"use strict";

const fs = require("fs");

const { CARE_KINDS, HABITATS, SPECIES, STATUSES } = require("./domain");
const { createJournal } = require("./journal");
const { LexError, decodeArgs, decodeChoice, decodeId, decodeInt, requireKeys,
  tokenize } = require("./lexer");
const { renderRow, summarize } = require("./metrics");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { filterResidents, rankResidents } = require("./search");

const COMMAND_ARGS = {
  RESCUE: new Set(["id", "species", "habitat", "health"]),
  CARE: new Set(["id", "kind", "units"]),
  RELEASE: new Set(["id"]),
  ROLLBACK: new Set(["steps"]),
  FILTER: new Set(["species", "habitat", "status", "min_wellness"]),
  LEADERBOARD: new Set(["top"]),
  STATS: new Set(),
};

const STOP_WORDS = new Set(["EXIT", "QUIT"]);

function normalize(command, pairs) {
  const args = decodeArgs(pairs, COMMAND_ARGS[command]);
  if (command === "RESCUE") {
    requireKeys(args, ["id", "species", "habitat", "health"]);
    args.id = decodeId(args.id);
    args.species = decodeChoice(args.species, SPECIES);
    args.habitat = decodeChoice(args.habitat, HABITATS);
    args.health = decodeInt(args.health, 0, 100);
  } else if (command === "CARE") {
    requireKeys(args, ["id", "kind", "units"]);
    args.id = decodeId(args.id);
    args.kind = decodeChoice(args.kind, CARE_KINDS);
    args.units = decodeInt(args.units, 1, 9);
  } else if (command === "RELEASE") {
    requireKeys(args, ["id"]);
    args.id = decodeId(args.id);
  } else if (command === "ROLLBACK") {
    requireKeys(args, ["steps"]);
    args.steps = decodeInt(args.steps, 1, 512);
  } else if (command === "FILTER") {
    if ("species" in args) {
      args.species = decodeChoice(args.species, SPECIES);
    }
    if ("habitat" in args) {
      args.habitat = decodeChoice(args.habitat, HABITATS);
    }
    if ("status" in args) {
      args.status = decodeChoice(args.status, STATUSES);
    }
    if ("min_wellness" in args) {
      args.min_wellness = decodeInt(args.min_wellness, 0, 100);
    }
  } else if (command === "LEADERBOARD") {
    requireKeys(args, ["top"]);
    args.top = decodeInt(args.top, 1, 50);
  }
  return args;
}

function dispatch(session, command, args) {
  if (command === "RESCUE") {
    return [session.engine.rescue(args)];
  }
  if (command === "CARE") {
    return [session.engine.care(args)];
  }
  if (command === "RELEASE") {
    return [session.engine.release(args)];
  }
  if (command === "ROLLBACK") {
    if (!session.journal.replay(session.registry, args.steps)) {
      throw new LexError("EMPTY");
    }
    return ["OK ROLLBACK steps=" + args.steps + " depth=" + session.journal.depth()];
  }
  if (command === "FILTER") {
    const rows = filterResidents(session.registry, args);
    return ["OK FILTER count=" + rows.length].concat(rows.map(renderRow));
  }
  if (command === "LEADERBOARD") {
    const rows = rankResidents(session.registry, args.top);
    return ["OK LEADERBOARD count=" + rows.length].concat(rows.map(renderRow));
  }
  return [summarize(session.registry)];
}

function createSession() {
  const registry = createRegistry();
  const journal = createJournal();
  return { registry, journal, engine: createEngine(registry, journal) };
}

function handle(session, line) {
  const request = tokenize(line);
  if (request.command === null) {
    return { lines: [], stop: false };
  }
  if (STOP_WORDS.has(request.command)) {
    return { lines: [], stop: true };
  }
  if (!Object.prototype.hasOwnProperty.call(COMMAND_ARGS, request.command)) {
    throw new LexError("UNKNOWN");
  }
  return { lines: dispatch(session, request.command, normalize(request.command, request.pairs)),
    stop: false };
}

function run(text) {
  const session = createSession();
  const output = [];
  const lines = text.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    try {
      const result = handle(session, lines[index]);
      for (let row = 0; row < result.lines.length; row += 1) {
        output.push(result.lines[row]);
      }
      if (result.stop) {
        break;
      }
    } catch (error) {
      if (error instanceof LexError) {
        output.push("ERR " + error.code);
      } else {
        throw error;
      }
    }
  }
  process.stdout.write(output.map((line) => line + "\n").join(""));
}

if (require.main === module) {
  run(fs.readFileSync(0, "utf8"));
}

module.exports = { run, normalize, dispatch, createSession };
