"use strict";
const { parseBound, validId } = require("./lexer");
const { parseEntity, MIN_YEAR, MAX_YEAR, MIN_SCORE, MAX_SCORE } = require("./domain");

function createOps(registry, journal) {
  function register(args) {
    if (args.length !== 6 || !validId(args[0])) {
      return "ERR BAD_ARG";
    }
    const item = parseEntity(args);
    if (item === undefined) {
      return "ERR BAD_ARG";
    }
    if (registry.get(item.id) !== undefined) {
      return "ERR DUP";
    }
    journal.record(registry);
    registry.add(item);
    return "OK REGISTER " + item.id;
  }
  function update(args) {
    if (args.length !== 3 || !validId(args[0])) {
      return "ERR BAD_ARG";
    }
    const item = registry.get(args[0]);
    if (item === undefined) {
      return "ERR NOT_FOUND";
    }
    const score = parseBound(args[1], MIN_SCORE, MAX_SCORE);
    const year = parseBound(args[2], MIN_YEAR, MAX_YEAR);
    if (score === undefined || year === undefined) {
      return "ERR BAD_ARG";
    }
    journal.record(registry);
    item.score = score;
    item.year = year;
    return "OK UPDATE " + item.id;
  }
  function remove(args) {
    if (args.length !== 1 || !validId(args[0])) {
      return "ERR BAD_ARG";
    }
    if (registry.get(args[0]) === undefined) {
      return "ERR NOT_FOUND";
    }
    journal.record(registry);
    registry.remove(args[0]);
    return "OK REMOVE " + args[0];
  }
  function rollback(args) {
    const count = args.length === 1 ? parseBound(args[0], 1, 1000) : undefined;
    if (count === undefined) {
      return "ERR BAD_ARG";
    }
    if (!journal.undo(registry, count)) {
      return "ERR EMPTY";
    }
    return "OK ROLLBACK " + count;
  }
  return { register, update, remove, rollback };
}

module.exports = { createOps };
