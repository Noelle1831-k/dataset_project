"use strict";

const lexer = require("./lexer");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const domain = require("./domain");

const UPDATE_KEYS = ["id", "cost", "slots", "status", "duration"];

function requireKeys(values, keys) {
  // Enforce an exact key set, rejecting unknown and missing assignments.
  for (const key of values.keys()) {
    if (!keys.includes(key)) {
      throw lexer.fail("EXTRA_ARG");
    }
  }
  for (const key of keys) {
    if (!values.has(key)) {
      throw lexer.fail("BAD_FIELD");
    }
  }
}

function requireOptional(values, keys) {
  for (const key of values.keys()) {
    if (!keys.includes(key)) {
      throw lexer.fail("EXTRA_ARG");
    }
  }
}

function readIdent(values) {
  return lexer.parseWord(values.get("id"), 1, 32, lexer.ID_ALPHABET, "BAD_ID");
}

function createEngine() {
  // Owns the repository plus journal and applies every mutation command.
  const repo = createRegistry();
  const journal = createJournal();

  function get(ident) {
    const exp = repo.get(ident);
    if (exp === null) {
      throw lexer.fail("NOT_FOUND");
    }
    return exp;
  }

  function register(fields) {
    const values = lexer.fieldMap(fields);
    const exp = domain.createExperience(values);
    if (repo.has(exp.ident)) {
      throw lexer.fail("DUP_ID");
    }
    repo.add(exp);
    journal.record("REGISTER", exp.ident);
    return [`OK REGISTER id=${exp.ident}`];
  }

  function update(fields) {
    const values = lexer.fieldMap(fields);
    requireOptional(values, UPDATE_KEYS);
    if (!values.has("id")) {
      throw lexer.fail("BAD_FIELD");
    }
    const ident = readIdent(values);
    const exp = get(ident);
    if (values.size === 1) {
      throw lexer.fail("NO_FIELDS");
    }
    const parsed = new Map();
    for (const key of values.keys()) {
      if (key !== "id") {
        parsed.set(key, domain.validateUpdate(key, values.get(key)));
      }
    }
    const before = [exp.cost, exp.slots, exp.status, exp.duration];
    for (const [key, value] of parsed) {
      exp[key] = value;
    }
    journal.record("UPDATE", ident, before);
    return [`OK UPDATE id=${ident}`];
  }

  function remove(fields) {
    const values = lexer.fieldMap(fields);
    requireKeys(values, ["id"]);
    const ident = readIdent(values);
    const exp = get(ident);
    const snapshot = domain.snapshotOf(exp);
    repo.remove(ident);
    journal.record("REMOVE", ident, snapshot);
    return [`OK REMOVE id=${ident}`];
  }

  function book(fields) {
    const values = lexer.fieldMap(fields);
    requireKeys(values, ["id", "guests"]);
    const ident = readIdent(values);
    const guests = lexer.parseRange(values.get("guests"), 1, domain.GUESTS_MAX);
    const exp = get(ident);
    if (!domain.isActive(exp)) {
      throw lexer.fail("PAUSED");
    }
    if (exp.slots < guests) {
      throw lexer.fail("NO_SLOTS");
    }
    const total = domain.applyBooking(exp, guests);
    journal.record("BOOK", ident, { guests, total });
    return [`OK BOOK id=${ident} guests=${guests} total=${total} left=${exp.slots}`];
  }

  function review(fields) {
    const values = lexer.fieldMap(fields);
    requireKeys(values, ["id", "rating"]);
    const ident = readIdent(values);
    const rating = lexer.parseRange(values.get("rating"), 1, 5);
    const exp = get(ident);
    const average = domain.addReview(exp, rating);
    journal.record("REVIEW", ident, rating);
    return [`OK REVIEW id=${ident} rating_bp=${average} reviews=${exp.ratingCount}`];
  }

  function rollback(fields) {
    const values = lexer.fieldMap(fields);
    requireOptional(values, ["n"]);
    let count = 1;
    if (values.has("n")) {
      count = lexer.parseRange(values.get("n"), 1, 100);
    }
    const undone = journal.undo(repo, count);
    if (undone < 0) {
      throw lexer.fail("NO_HISTORY");
    }
    return [`OK ROLLBACK undone=${undone} remaining=${journal.depth()}`];
  }

  const handlers = { REGISTER: register, UPDATE: update, REMOVE: remove,
    BOOK: book, REVIEW: review, ROLLBACK: rollback };

  function handles(command) {
    return Object.prototype.hasOwnProperty.call(handlers, command);
  }

  function execute(command, fields) {
    return handlers[command](fields);
  }

  return { repo, journal, handles, execute };
}

module.exports = { createEngine, requireKeys, requireOptional, readIdent };
