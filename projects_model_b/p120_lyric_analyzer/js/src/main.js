"use strict";

const fs = require("fs");
const { ProtocolError, tokenize, textArg, rejectUnknown } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { createSearcher } = require("./search");
const { calculateSong, renderAnalysis } = require("./metrics");

function dispatch(verb, fields, operations, searcher, registry) {
  if (verb === "EXIT" || verb === "QUIT") {
    if (Object.keys(fields).length) {
      throw new ProtocolError("ARG");
    }
    return { lines: [], stop: true };
  }
  if (verb === "REGISTER") {
    return { lines: operations.register(fields), stop: false };
  }
  if (verb === "UPDATE") {
    return { lines: operations.update(fields), stop: false };
  }
  if (verb === "REMOVE") {
    return { lines: operations.remove(fields), stop: false };
  }
  if (verb === "ROLLBACK") {
    return { lines: operations.rollback(fields), stop: false };
  }
  if (verb === "ANALYZE") {
    rejectUnknown(fields, ["id"]);
    const sid = textArg(fields, "id", true, 20);
    const song = registry.get(sid);
    if (song === null) {
      throw new ProtocolError("NOT_FOUND");
    }
    return { lines: renderAnalysis(song, calculateSong(song)), stop: false };
  }
  if (verb === "FILTER") {
    return { lines: searcher.filter(fields), stop: false };
  }
  if (verb === "LEADERBOARD") {
    return { lines: searcher.leaderboard(fields), stop: false };
  }
  throw new ProtocolError("UNKNOWN");
}

function run(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const searcher = createSearcher(registry);
  const output = [];
  for (const raw of input.split("\n")) {
    try {
      const parsed = tokenize(raw);
      if (!parsed.present) {
        continue;
      }
      const result = dispatch(parsed.verb, parsed.fields, operations, searcher, registry);
      for (const line of result.lines) {
        output.push(line);
      }
      if (result.stop) {
        break;
      }
    } catch (error) {
      if (error instanceof ProtocolError) {
        output.push("ERR " + error.code);
      } else {
        output.push("ERR SYNTAX");
      }
    }
  }
  process.stdout.write(output.length ? output.join("\n") + "\n" : "");
  return 0;
}

run(fs.readFileSync(0, "utf8"));
