"use strict";

const { createColor: buildColor } = require("./domain");
const { decodeInt, decodeId, decodeHex, decodeRole } = require("./lexer");

function decodeDefine(args) {
  if (args.length !== 3) {
    return { error: "ERR ARITY" };
  }
  const ident = decodeId(args[0]);
  if (ident === undefined) {
    return { error: "ERR BAD_ID" };
  }
  const hexCode = decodeHex(args[1]);
  if (hexCode === undefined) {
    return { error: "ERR BAD_HEX" };
  }
  const role = decodeRole(args[2]);
  if (role === undefined) {
    return { error: "ERR BAD_ROLE" };
  }
  return { value: { ident, hexCode, role } };
}

function decodeUpdate(args) {
  if (args.length !== 2 && args.length !== 3) {
    return { error: "ERR ARITY" };
  }
  const ident = decodeId(args[0]);
  if (ident === undefined) {
    return { error: "ERR BAD_ID" };
  }
  const hexCode = decodeHex(args[1]);
  if (hexCode === undefined) {
    return { error: "ERR BAD_HEX" };
  }
  let role;
  if (args.length === 3) {
    role = decodeRole(args[2]);
    if (role === undefined) {
      return { error: "ERR BAD_ROLE" };
    }
  }
  return { value: { ident, hexCode, role } };
}

function createOperations(registry, journal) {
  function define(args) {
    const parsed = decodeDefine(args);
    if (parsed.error) {
      return [parsed.error];
    }
    const { ident, hexCode, role } = parsed.value;
    if (registry.has(ident)) {
      return ["ERR DUP_ID"];
    }
    journal.record("DEFINE", registry.snapshot());
    registry.add(buildColor(ident, hexCode, role));
    return [`OK DEFINED ${ident}`];
  }

  function update(args) {
    const parsed = decodeUpdate(args);
    if (parsed.error) {
      return [parsed.error];
    }
    const { ident, hexCode } = parsed.value;
    let { role } = parsed.value;
    if (!registry.has(ident)) {
      return ["ERR NOT_FOUND"];
    }
    if (role === undefined) {
      role = registry.get(ident).role;
    }
    journal.record("UPDATE", registry.snapshot());
    registry.replace(buildColor(ident, hexCode, role));
    return [`OK UPDATED ${ident}`];
  }

  function remove(args) {
    if (args.length !== 1) {
      return ["ERR ARITY"];
    }
    const ident = decodeId(args[0]);
    if (ident === undefined) {
      return ["ERR BAD_ID"];
    }
    if (!registry.has(ident)) {
      return ["ERR NOT_FOUND"];
    }
    journal.record("REMOVE", registry.snapshot());
    registry.remove(ident);
    return [`OK REMOVED ${ident}`];
  }

  function rollback(args) {
    if (args.length !== 1) {
      return ["ERR ARITY"];
    }
    const steps = decodeInt(args[0], 1, 1000000);
    if (steps === undefined) {
      return ["ERR BAD_ARG"];
    }
    if (journal.available() === 0) {
      return ["ERR EMPTY"];
    }
    return [`OK ROLLBACK ${journal.rewind(steps, registry)}`];
  }

  return { define, update, remove, rollback };
}

module.exports = { createOperations, decodeDefine, decodeUpdate };
