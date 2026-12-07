"use strict";

const { cloneBook, createBook, createPhrase, findPhrase } = require("./domain");
const { CATEGORIES, GOALS, hasField, isWord, parseInteger, requireFields } = require("./lexer");
const { MAX_BOOKS, MAX_PHRASES } = require("./registry");
const { buildLeaderboard } = require("./search");

function fail(code) {
  return { lines: ["ERR " + code], stop: false };
}

function pick(fields, key, low, high, fallback = null) {
  if (!hasField(fields, key)) return { value: fallback, error: null };
  const number = parseInteger(fields[key]);
  if (number === null || number < low || number > high) {
    return { value: null, error: "ARG" };
  }
  return { value: number, error: null };
}

function createOperationEngine(registry, journal) {
  function register(fields) {
    const fieldError = requireFields(fields, new Set(["id", "level", "goal"]),
      new Set(["id", "level", "goal"]));
    if (fieldError !== null) return fail(fieldError);
    const bookId = fields.id;
    if (!isWord(bookId, 10)) return fail("ARG");
    const level = pick(fields, "level", 1, 5);
    if (level.error !== null) return fail(level.error);
    if (!GOALS.has(fields.goal)) return fail("ARG");
    if (registry.get(bookId) !== null) return fail("EXISTS");
    if (registry.count() >= MAX_BOOKS) return fail("LIMIT");
    registry.add(createBook(bookId, level.value, fields.goal));
    journal.record("REGISTER", null, bookId);
    return { lines: ["OK REGISTER " + bookId + " level=" + level.value + " goal=" + fields.goal], stop: false };
  }

  function add(fields) {
    const fieldError = requireFields(fields, new Set(["id", "text", "cat", "level"]),
      new Set(["id", "text", "cat"]));
    if (fieldError !== null) return fail(fieldError);
    const book = registry.get(fields.id);
    if (book === null) return fail("NOT_FOUND");
    if (!isWord(fields.text) || !CATEGORIES.has(fields.cat)) return fail("ARG");
    const level = pick(fields, "level", 1, 5, 1);
    if (level.error !== null) return fail(level.error);
    if (book.phrases.length >= MAX_PHRASES) return fail("LIMIT");
    const before = cloneBook(book);
    const pid = book.nextPid;
    book.nextPid += 1;
    book.phrases.push(createPhrase(pid, fields.text, fields.cat, level.value));
    journal.record("ADD", before, book.bookId);
    return { lines: ["OK ADD " + book.bookId + " pid=" + pid + " cat=" + fields.cat + " level=" + level.value], stop: false };
  }

  function update(fields) {
    const fieldError = requireFields(fields, new Set(["id", "level", "goal"]), new Set(["id"]));
    if (fieldError !== null) return fail(fieldError);
    if (Object.keys(fields).length === 1) return fail("ARG");
    const book = registry.get(fields.id);
    if (book === null) return fail("NOT_FOUND");
    const level = pick(fields, "level", 1, 5, book.level);
    if (level.error !== null) return fail(level.error);
    const goal = hasField(fields, "goal") ? fields.goal : book.goal;
    if (!GOALS.has(goal)) return fail("ARG");
    const before = cloneBook(book);
    book.level = level.value;
    book.goal = goal;
    journal.record("UPDATE", before, book.bookId);
    return { lines: ["OK UPDATE " + book.bookId + " level=" + level.value + " goal=" + goal], stop: false };
  }

  function remove(fields) {
    const fieldError = requireFields(fields, new Set(["id", "pid"]), new Set(["id"]));
    if (fieldError !== null) return fail(fieldError);
    const book = registry.get(fields.id);
    if (book === null) return fail("NOT_FOUND");
    const pid = pick(fields, "pid", 1, 1000000);
    if (pid.error !== null) return fail(pid.error);
    const before = cloneBook(book);
    if (!hasField(fields, "pid")) {
      registry.remove(book.bookId);
      journal.record("REMOVE_BOOK", before, book.bookId);
      return { lines: ["OK REMOVE book=" + book.bookId], stop: false };
    }
    if (findPhrase(book, pid.value) === null) return fail("NOT_FOUND");
    book.phrases = book.phrases.filter((phrase) => phrase.pid !== pid.value);
    journal.record("REMOVE_PHRASE", before, book.bookId);
    return { lines: ["OK REMOVE " + book.bookId + " pid=" + pid.value], stop: false };
  }

  function quiz(fields) {
    const fieldError = requireFields(fields, new Set(["id", "pid", "ok"]),
      new Set(["id", "pid", "ok"]));
    if (fieldError !== null) return fail(fieldError);
    const book = registry.get(fields.id);
    if (book === null) return fail("NOT_FOUND");
    const pid = pick(fields, "pid", 1, 1000000);
    if (pid.error !== null) return fail(pid.error);
    const ok = pick(fields, "ok", 0, 1);
    if (ok.error !== null) return fail(ok.error);
    const phrase = findPhrase(book, pid.value);
    if (phrase === null) return fail("NOT_FOUND");
    const before = cloneBook(book);
    phrase.attempts += 1;
    phrase.correct += ok.value;
    journal.record("QUIZ", before, book.bookId);
    return { lines: ["OK QUIZ " + book.bookId + " pid=" + pid.value + " attempts=" + phrase.attempts + " correct=" + phrase.correct], stop: false };
  }

  function leaderboard(fields) {
    const fieldError = requireFields(fields, new Set(["top", "category", "level"]), new Set());
    if (fieldError !== null) return fail(fieldError);
    const top = pick(fields, "top", 1, 50, 5);
    if (top.error !== null) return fail(top.error);
    const category = hasField(fields, "category") ? fields.category : null;
    if (category !== null && !CATEGORIES.has(category)) return fail("ARG");
    const level = pick(fields, "level", 1, 5);
    if (level.error !== null) return fail(level.error);
    return { lines: buildLeaderboard(registry, top.value, category, level.value), stop: false };
  }

  function rollback(fields) {
    const fieldError = requireFields(fields, new Set(["n"]), new Set(["n"]));
    if (fieldError !== null) return fail(fieldError);
    const count = pick(fields, "n", 1, 100);
    if (count.error !== null) return fail(count.error);
    if (journal.size() === 0) return fail("EMPTY");
    if (count.value > journal.size()) return fail("ARG");
    const restored = journal.rollback(registry, count.value);
    return { lines: ["OK ROLLBACK restored=" + restored + " depth=" + journal.size()], stop: false };
  }

  const handlers = { REGISTER: register, ADD: add, UPDATE: update, REMOVE: remove, QUIZ: quiz, LEADERBOARD: leaderboard, ROLLBACK: rollback };

  return {
    execute(command, fields) {
      if (!Object.prototype.hasOwnProperty.call(handlers, command)) return fail("SYNTAX");
      return handlers[command](fields);
    }
  };
}

module.exports = { createOperationEngine, pick };
