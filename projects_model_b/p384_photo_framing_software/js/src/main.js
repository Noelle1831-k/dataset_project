"use strict";

// Branch command router and stdin-to-stdout CLI loop.
const fs = require("fs");
const { EFFECT_BONUS, STYLE_BONUS, buildFrame, DomainError } = require("./domain");
const { createJournal } = require("./journal");
const { LexError, STYLES, EFFECTS, tokenize, decodeId, decodeInt,
  decodeChoice, splitPairs, decodeFilterClauses } = require("./lexer");
const { summarize, detail } = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { filterFrames, leaderboard } = require("./search");

function decodeUpdates(tokens) {
  const changes = [];
  for (const pair of splitPairs(tokens)) {
    if (pair.key === "style") changes.push({ key: pair.key, value: decodeChoice(pair.value, STYLES) });
    else if (pair.key === "effect") changes.push({ key: pair.key, value: decodeChoice(pair.value, EFFECTS) });
    else if (pair.key === "width") changes.push({ key: pair.key, value: decodeInt(pair.value, 1, 2000) });
    else changes.push({ key: pair.key, value: decodeInt(pair.value, 0, 500) });
  }
  return changes;
}

function createApplication() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperations(registry, journal);

  function dispatch(tokens) {
    const command = tokens[0];
    if (command === "EXIT" || command === "QUIT") return null;
    if (command === "REGISTER") {
      if (tokens.length !== 6) throw new LexError("SYNTAX");
      const frame = buildFrame(decodeId(tokens[1]), decodeChoice(tokens[2], STYLES),
        decodeInt(tokens[3], 1, 2000), decodeInt(tokens[4], 0, 500),
        decodeChoice(tokens[5], EFFECTS));
      return engine.register(frame);
    }
    if (command === "UPDATE") {
      if (tokens.length < 3) throw new LexError("SYNTAX");
      return engine.update(decodeId(tokens[1]), decodeUpdates(tokens.slice(2)));
    }
    if (command === "REMOVE") {
      if (tokens.length !== 2) throw new LexError("SYNTAX");
      return engine.remove(decodeId(tokens[1]));
    }
    if (command === "ROLLBACK") {
      if (tokens.length !== 2) throw new LexError("SYNTAX");
      return engine.rollback(decodeInt(tokens[1], 1, 1000000));
    }
    if (command === "FILTER") return filterFrames(registry.allFrames(), decodeFilterClauses(tokens.slice(1)));
    if (command === "LEADERBOARD") {
      if (tokens.length !== 2) throw new LexError("SYNTAX");
      return leaderboard(registry.allFrames(), decodeInt(tokens[1], 1, 100));
    }
    if (command === "REPORT") {
      if (tokens.length === 1 || (tokens.length === 2 && tokens[1] === "ALL")) {
        return summarize(registry.allFrames());
      }
      if (tokens.length === 2) return detail(registry.get(decodeId(tokens[1])), journal.revision());
      throw new LexError("SYNTAX");
    }
    throw new LexError("UNKNOWN_COMMAND");
  }

  function handle(tokens) {
    try {
      const text = dispatch(tokens);
      if (text === null) return { ok: true, text: "", stop: true };
      return { ok: true, text, stop: false };
    } catch (error) {
      if (error instanceof LexError || error instanceof DomainError) {
        return { ok: false, text: `ERR ${error.code}`, stop: false };
      }
      return { ok: false, text: "ERR ARG", stop: false };
    }
  }

  return { handle, registry, journal };
}

function main() {
  const app = createApplication();
  const input = fs.readFileSync(0, "utf8");
  for (const line of input.split("\n")) {
    const tokens = tokenize(line);
    if (tokens.length === 0) continue;
    const result = app.handle(tokens);
    if (result.ok && result.stop) break;
    console.log(result.text);
  }
}

main();
