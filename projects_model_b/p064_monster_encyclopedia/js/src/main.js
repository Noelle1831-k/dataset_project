"use strict";
const fs = require("fs");
const { LexError, decodeInt, tokenize, keyValues } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { register, update, defeat } = require("./ops");
const { filterRecords } = require("./search");
const { report } = require("./metrics");

const reg = createRegistry();
const journal = createJournal();

function mutate(handler, pairs) {
  journal.record(reg);
  let lines;
  try {
    lines = handler(reg, pairs);
  } catch (error) {
    journal.dropLast();
    throw error;
  }
  if (!lines[0].startsWith("OK")) journal.dropLast();
  return lines;
}

function route(verb, pairs) {
  if (verb === "REGISTER") return mutate(register, pairs);
  if (verb === "UPDATE") return mutate(update, pairs);
  if (verb === "DEFEAT") return mutate(defeat, pairs);
  if (verb === "INSPECT") {
    if (Object.keys(pairs).length !== 1) throw new LexError("shape");
    const id = decodeInt(pairs.id);
    const monster = reg.get(id);
    return monster ? [`MONSTER id=${monster.id} name=${monster.name} element=${monster.element} ` +
      `hp=${monster.hp} atk=${monster.atk} def=${monster.defense} reward=${monster.reward} ` +
      `tier=${monster.reward >= 50 ? "boss" : monster.reward >= 20 ? "elite" : "normal"} defeated=${monster.defeated}`]
      : [`ERR NOT_FOUND id=${id}`];
  }
  if (verb === "FILTER") return filterRecords(reg, pairs);
  if (verb === "ROLLBACK") {
    if (Object.keys(pairs).length !== 1) throw new LexError("shape");
    return [journal.rollback(reg, decodeInt(pairs.n))];
  }
  if (verb === "REPORT") {
    if (Object.keys(pairs).length !== 0) throw new LexError("shape");
    return [report(reg)];
  }
  return [`ERR UNKNOWN verb=${verb}`];
}

const input = fs.readFileSync(0, "utf8");
for (const raw of input.split(/\r?\n/)) {
  const tokens = tokenize(raw);
  if (tokens.length === 0) continue;
  const verb = tokens[0].toUpperCase();
  if (verb === "EXIT" || verb === "QUIT") break;
  try {
    for (const line of route(verb, keyValues(tokens))) console.log(line);
  } catch (error) {
    console.log(error instanceof LexError ? "ERR SYNTAX" : "ERR ARG");
  }
}
