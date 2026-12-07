"use strict";

const fs = require("fs");
const { computeProfile } = require("./domain");
const { parseCommand, rejectUnknown, toPairs, validateId } = require("./lexer");
const { createJournal } = require("./journal");
const { bucketReport, renderProfile } = require("./metrics");
const { createOps } = require("./ops");
const { createRegistry } = require("./registry");
const { filterTracks, leaderboard } = require("./search");

const VERBS = ["REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER",
  "LEADERBOARD", "INSPECT", "REPORT", "EXIT", "QUIT"];

function inspectTrack(registry, tokens) {
  let ident = "";
  if (tokens.length === 1 && !tokens[0].includes("=")) {
    ident = tokens[0];
  } else {
    const pairs = toPairs(tokens);
    if (pairs === null || !rejectUnknown(pairs, ["id"])) {
      return ["ERR SYNTAX"];
    }
    if (!("id" in pairs)) {
      return ["ERR ARG"];
    }
    ident = pairs.id;
  }
  if (!validateId(ident)) {
    return ["ERR ARG"];
  }
  const track = registry.get(ident);
  if (track === undefined) {
    return ["ERR NOT_FOUND"];
  }
  const profile = computeProfile(track);
  return [
    "TRACK " + track.ident + " key=" + track.key + " tempo=" + track.tempo +
      " instr=" + track.instr + " harm=" + track.harm + " loud=" + track.loud,
    renderProfile(profile),
    "OK INSPECT " + track.ident,
  ];
}

function dispatch(state, verb, tokens) {
  if (verb === "REGISTER") {
    return { lines: state.ops.register(tokens), stop: false };
  }
  if (verb === "UPDATE") {
    return { lines: state.ops.update(tokens), stop: false };
  }
  if (verb === "REMOVE") {
    return { lines: state.ops.remove(tokens), stop: false };
  }
  if (verb === "ROLLBACK") {
    return { lines: state.ops.rollback(tokens), stop: false };
  }
  if (verb === "FILTER") {
    return { lines: filterTracks(state.registry, tokens), stop: false };
  }
  if (verb === "LEADERBOARD") {
    return { lines: leaderboard(state.registry, tokens), stop: false };
  }
  if (verb === "INSPECT") {
    return { lines: inspectTrack(state.registry, tokens), stop: false };
  }
  if (verb === "REPORT") {
    return { lines: bucketReport(state.registry, tokens), stop: false };
  }
  return { lines: ["ERR SYNTAX"], stop: false };
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const state = { registry, journal, ops: createOps(registry, journal) };
  const out = [];
  for (const raw of text.split("\n")) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const parsed = parseCommand(line);
    if (parsed.verb === "EXIT" || parsed.verb === "QUIT") {
      if (parsed.tokens.length !== 0) {
        out.push("ERR SYNTAX");
        continue;
      }
      out.push("BYE");
      process.stdout.write(out.join("\n") + "\n");
      return 0;
    }
    const result = dispatch(state, parsed.verb, parsed.tokens);
    for (const output of result.lines) {
      out.push(output);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { VERBS, inspectTrack, dispatch, run, main };
