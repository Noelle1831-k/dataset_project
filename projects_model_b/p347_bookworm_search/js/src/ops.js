"use strict";

const { LexError } = require("./lexer");
const { patchBook } = require("./domain");

function createOps(repo, journal) {
  const capacity = 1024;
  let mutations = 0;

  function register(book) {
    if (repo.size() >= capacity) throw new LexError("RANGE", "capacity");
    repo.add(book);
    journal.record("REGISTER", book.bid, null);
    mutations += 1;
    return "OK " + book.bid;
  }

  function update(bid, patch) {
    const before = repo.requireBook(bid);
    const after = patchBook(before, patch);
    repo.replace(after);
    journal.record("UPDATE", bid, before);
    mutations += 1;
    return "OK " + bid;
  }

  function remove(bid) {
    const before = repo.remove(bid);
    journal.record("REMOVE", bid, before);
    mutations += 1;
    return "OK " + bid;
  }

  function rollback(steps) {
    const outcome = journal.replay(repo, steps);
    mutations += outcome.applied;
    return outcome;
  }

  function usage() {
    const count = repo.size();
    return { count: count, capacity: capacity, percent: Math.floor((count * 100) / capacity) };
  }

  return { register, update, remove, rollback, usage };
}

module.exports = { createOps };
