"use strict";

const lexer = require("./lexer");
const domain = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function renderAck(action, flow) {
  return ("OK " + action + " id=" + flow.id + " bytes=" + flow.bytes + " score=" + flow.score +
    " severity=" + flow.severity + " alert=" + flow.alert);
}

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(pairs) {
    lexer.requireKeys(pairs, ["id", "src", "dst", "proto", "bytes", "port"]);
    const id = lexer.validateId(pairs.id);
    const src = lexer.validateIp(pairs.src);
    const dst = lexer.validateIp(pairs.dst);
    const proto = lexer.validateProto(pairs.proto);
    const bytes = lexer.validateBytes(pairs.bytes);
    const port = lexer.validatePort(pairs.port);
    if (registry.get(id) !== null) {
      throw new lexer.LexError("DUPLICATE");
    }
    const flow = domain.createFlow(id, src, dst, proto, bytes, port);
    journal.record("REGISTER", id, registry.snapshot());
    registry.add(flow);
    return { ok: true, lines: [renderAck("REGISTER", flow)] };
  }

  function update(pairs) {
    lexer.requireKeys(pairs, ["id", "bytes"]);
    const id = lexer.validateId(pairs.id);
    const bytes = lexer.validateBytes(pairs.bytes);
    const previous = registry.get(id);
    if (previous === null) {
      throw new lexer.LexError("NOT_FOUND");
    }
    const flow = domain.rescoreFlow(previous, bytes);
    journal.record("UPDATE", id, registry.snapshot());
    registry.replace(flow);
    return { ok: true, lines: [renderAck("UPDATE", flow)] };
  }

  function remove(pairs) {
    lexer.requireKeys(pairs, ["id"]);
    const id = lexer.validateId(pairs.id);
    if (registry.get(id) === null) {
      throw new lexer.LexError("NOT_FOUND");
    }
    journal.record("REMOVE", id, registry.snapshot());
    registry.remove(id);
    return { ok: true, lines: ["OK REMOVE id=" + id + " remaining=" + registry.count()] };
  }

  function rollback(pairs) {
    lexer.requireKeys(pairs, []);
    const frame = journal.rollback();
    if (frame === null) {
      throw new lexer.LexError("EMPTY_JOURNAL");
    }
    registry.restore(frame.frames);
    return { ok: true, lines: ["OK ROLLBACK action=" + frame.action + " id=" + frame.id +
      " depth=" + journal.depth()] };
  }

  return { registry, journal, register, update, remove, rollback };
}

module.exports = { createOperationEngine, renderAck };
