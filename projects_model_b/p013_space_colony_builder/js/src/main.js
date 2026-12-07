"use strict";
// CommonJS stdin-to-stdout command router for the colony engine.

const fs = require("fs");
const {
  COMMANDS, MAX_TICKS, MIN_TICKS, parseInteger, tokenize, upper, validIdent,
} = require("./lexer");
const { STRUCTURES } = require("./domain");
const { createJournal } = require("./journal");
const { rankLines, statusLine } = require("./metrics");
const { createOps } = require("./ops");
const { createRegistry } = require("./registry");
const { topColonies } = require("./search");

const STOP_WORDS = ["EXIT", "QUIT"];

function emitReply(reply) {
  if (reply.code === "OK") {
    console.log(reply.text);
  } else {
    console.log(`ERR ${reply.code}`);
  }
}

function route(tokens, repo, engine) {
  const command = upper(tokens[0]);
  if (STOP_WORDS.includes(command)) {
    if (tokens.length === 1) {
      return true;
    }
    console.log("ERR ARG");
    return false;
  }
  if (!COMMANDS.includes(command)) {
    console.log("ERR SYNTAX");
    return false;
  }
  switch (command) {
    case "FOUND":
      if (tokens.length !== 3 || !validIdent(tokens[1])) {
        console.log("ERR ARG");
      } else {
        emitReply(engine.found(tokens[1], tokens[2].toLowerCase()));
      }
      break;
    case "BUILD":
      if (tokens.length !== 3 || !validIdent(tokens[1])) {
        console.log("ERR ARG");
      } else {
        emitReply(engine.build(tokens[1], tokens[2].toLowerCase()));
      }
      break;
    case "ADVANCE": {
      const ticks = tokens.length === 3
        ? parseInteger(tokens[2], MIN_TICKS, MAX_TICKS) : null;
      if (ticks === null || !validIdent(tokens[1])) {
        console.log("ERR ARG");
      } else {
        emitReply(engine.advance(tokens[1], ticks));
      }
      break;
    }
    case "DEMOLISH":
      if (tokens.length !== 3 || !validIdent(tokens[1])) {
        console.log("ERR ARG");
      } else if (!Object.prototype.hasOwnProperty.call(STRUCTURES, tokens[2].toLowerCase())) {
        console.log("ERR STRUCTURE");
      } else {
        emitReply(engine.demolish(tokens[1], tokens[2].toLowerCase()));
      }
      break;
    case "STATUS": {
      if (tokens.length !== 2 || !validIdent(tokens[1])) {
        console.log("ERR ARG");
      } else {
        const colony = repo.find(tokens[1]);
        console.log(colony === undefined ? "ERR NOT_FOUND" : statusLine(colony));
      }
      break;
    }
    case "RANK":
      if (tokens.length !== 1) {
        console.log("ERR ARG");
      } else {
        for (const line of rankLines(topColonies(repo.allItems()))) {
          console.log(line);
        }
      }
      break;
    case "UNDO":
      if (tokens.length !== 2 || !validIdent(tokens[1])) {
        console.log("ERR ARG");
      } else {
        emitReply(engine.undo(tokens[1]));
      }
      break;
    default:
      console.log("ERR SYNTAX");
  }
  return false;
}

function main() {
  const repo = createRegistry();
  const journal = createJournal();
  const engine = createOps(repo, journal);
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (route(tokens, repo, engine)) {
      break;
    }
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { main, route, emitReply };
