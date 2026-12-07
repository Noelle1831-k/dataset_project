"use strict";

const { ProtocolError, parseInteger } = require("./lexer");
const { buildProduct, numericFields, productId } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(args) {
    const product = buildProduct(args);
    if (registry.get(product.pid) !== null) {
      throw new ProtocolError("EXISTS", "duplicate product");
    }
    journal.capture(registry.snapshot());
    registry.add(product);
    return product.pid;
  }

  function update(args) {
    if (args.length === 0) {
      throw new ProtocolError("SYNTAX", "UPDATE expects an id");
    }
    const pid = productId(args[0]);
    const current = registry.get(pid);
    if (current === null) {
      throw new ProtocolError("NOT_FOUND", "unknown product");
    }
    const numbers = numericFields(args.slice(1));
    journal.capture(registry.snapshot());
    registry.put({ ...current, ...numbers });
    return pid;
  }

  function remove(args) {
    if (args.length !== 1) {
      throw new ProtocolError("SYNTAX", "REMOVE expects one id");
    }
    const pid = productId(args[0]);
    if (registry.get(pid) === null) {
      throw new ProtocolError("NOT_FOUND", "unknown product");
    }
    journal.capture(registry.snapshot());
    registry.remove(pid);
    return pid;
  }

  function rollback(args) {
    if (args.length > 1) {
      throw new ProtocolError("SYNTAX", "ROLLBACK expects zero or one value");
    }
    const steps = args.length === 0 ? 1 : parseInteger(args[0], 1, 100);
    return journal.undo(registry, steps);
  }

  return { registry, journal, register, update, remove, rollback };
}

module.exports = { createEngine };
