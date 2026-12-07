"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const registry = require("./registry");

function failure(code) {
  return ["ERR " + code];
}

function createOperations(store, journal) {
  function register(args) {
    if (lexer.hasUnknown(args, ["id", "kind", "region", "duration", "score", "title"])) return failure("ARG");
    const built = domain.makeExpression(args);
    if (built.code) return failure(built.code);
    if (store.contains(built.value.id)) return failure("DUP");
    if (store.size() >= registry.LIMIT) return failure("STATE");
    journal.record(store);
    store.add(built.value);
    return [`OK id=${built.value.id} total=${store.size()}`];
  }

  function update(args) {
    if (lexer.hasUnknown(args, ["id", "score", "duration", "status"])) return failure("ARG");
    const id = lexer.readText(args, "id", 24);
    if (id.code) return failure(id.code);
    const old = store.get(id.value);
    if (old === undefined) return failure("NOTFOUND");
    const work = domain.cloneExpression(old);
    const code = domain.mutateExpression(work, args);
    if (code) return failure(code);
    journal.record(store);
    store.replace(work);
    return [`OK id=${id.value} score=${work.score} status=${work.status}`];
  }

  function remove(args) {
    if (lexer.hasUnknown(args, ["id"])) return failure("ARG");
    const id = lexer.readText(args, "id", 24);
    if (id.code) return failure(id.code);
    if (!store.contains(id.value)) return failure("NOTFOUND");
    journal.record(store);
    store.remove(id.value);
    return [`OK id=${id.value} total=${store.size()}`];
  }

  function rollback(args) {
    if (lexer.hasUnknown(args, ["n"])) return failure("ARG");
    const count = lexer.toInt(args.n, 1, 256);
    if (count.code) return failure(count.code);
    if (journal.depth() === 0) return failure("EMPTY");
    if (count.value > journal.checkpoint()) return failure("ARG");
    journal.rollback(store, count.value);
    return [`OK undone=${count.value} total=${store.size()}`];
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
