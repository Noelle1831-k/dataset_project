"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const { createEngine } = require("./ops");
const { createSearch } = require("./search");

function formatError(error) {
  const code = error.code;
  if (["DUP_KEY", "UNKNOWN_KEY", "MISSING", "BAD_TYPE"].includes(code)) return `ERR ${code} key=${error.key}`;
  if (code === "EXISTS" || code === "NOT_FOUND") return `ERR ${code} id=${error.field}`;
  if (code === "BAD_ARG") return `ERR BAD_ARG field=${error.field}`;
  if (code === "RANGE") return `ERR RANGE ${error.field}`;
  return `ERR ${code}`;
}

function execute(command, args, engine, search, emit) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(args).length > 0) throw new lexer.LexError("SYNTAX");
    return true;
  }
  if (command === "REGISTER") {
    const game = engine.register(args);
    emit(`OK REGISTER id=${game.id} total=${engine.registry.total()}`);
  } else if (command === "UPDATE") {
    const outcome = engine.update(args);
    emit(`OK UPDATE id=${outcome.game.id} changed=${outcome.changed} total=${engine.registry.total()}`);
  } else if (command === "REMOVE") {
    const game = engine.remove(args);
    emit(`OK REMOVE id=${game.id} total=${engine.registry.total()}`);
  } else if (command === "PREF") {
    emit(metrics.renderPref(engine.setPreferences(args)));
  } else if (command === "RECOMMEND") {
    const top = engine.recommendTop(args);
    const rows = search.rank(engine.registry.all(), engine.getPref(), top);
    emit(`OK RECOMMEND count=${rows.length}`);
    rows.forEach((row, offset) => emit(metrics.renderGame(offset + 1, row.game, row.score)));
  } else if (command === "ROLLBACK") {
    const outcome = engine.rollback(args);
    const profile = outcome.target.pref === null ? "none" : "set";
    emit(`OK ROLLBACK steps=${outcome.steps} history=${outcome.remaining} total=${engine.registry.total()} pref=${profile}`);
  } else if (command === "STATS") {
    if (Object.keys(args).length > 0) throw new lexer.LexError("SYNTAX");
    emit(metrics.renderStats(engine.statistics()));
  } else {
    emit(`ERR UNKNOWN_COMMAND cmd=${command}`);
  }
  return false;
}

function main() {
  const engine = createEngine();
  const search = createSearch();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    try {
      const parsed = lexer.parseLine(raw);
      if (parsed === null) continue;
      if (execute(parsed.command, parsed.args, engine, search, (line) => console.log(line))) break;
    } catch (error) {
      if (error instanceof lexer.LexError || error.code === "EXISTS" || error.code === "NOT_FOUND"
        || error.code === "BAD_ARG" || error.code === "EMPTY_HISTORY" || error.code === "RANGE"
        || error.code === "NO_PROFILE") {
        console.log(formatError(error));
      } else {
        throw error;
      }
    }
  }
}

module.exports = { execute, main };

if (require.main === module) main();
