"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createOperations() {
  const registry = createRegistry();
  const journal = createJournal();

  function decodeSci(token) {
    const pair = lexer.splitPair(token);
    if (pair === null) return null;
    const mantissa = lexer.parseInteger(pair[0], domain.MANTISSA_LIMIT);
    const exponent = lexer.parseInteger(pair[1], 99);
    if (!mantissa.ok || !exponent.ok) return null;
    return domain.calcSci(mantissa.value, exponent.value);
  }

  function register(tokens) {
    if (tokens.length < 4) return ["ERR SYNTAX"];
    const name = tokens[1];
    const kind = tokens[2];
    if (!lexer.validName(name)) return ["ERR BAD_NAME"];
    if (!lexer.validKind(kind)) return ["ERR BAD_KIND"];
    if (registry.find(name) !== null) return ["ERR DUP_NAME"];
    let value = null;
    if (kind === "CONV") {
      if (tokens.length !== 5 || !tokens[4].startsWith("unit=")) return ["ERR SYNTAX"];
      const amount = lexer.parseInteger(tokens[3], domain.VALUE_LIMIT);
      if (!amount.ok) return ["ERR BAD_VALUE"];
      value = domain.calcUnit(amount.value, tokens[4].slice(5));
      if (value === null) return ["ERR BAD_UNIT"];
    } else if (tokens.length !== 4) {
      return ["ERR SYNTAX"];
    } else if (kind === "SCI") {
      value = decodeSci(tokens[3]);
      if (value === null) return ["ERR BAD_SCI"];
    } else if (kind === "PCT") {
      const basis = lexer.parseUnsigned(tokens[3], domain.BP_LIMIT);
      if (!basis.ok) return ["ERR BAD_RANGE"];
      value = domain.calcPct(basis.value);
    } else {
      const parsed = lexer.parseInteger(tokens[3], domain.VALUE_LIMIT);
      if (!parsed.ok) return ["ERR BAD_VALUE"];
      value = parsed.value;
    }
    const record = registry.insert(
      domain.createRecord(registry.allocate(), name, kind, value)
    );
    journal.record(record.rid, null);
    return ["OK REGISTER " + record.rid + " " + record.name + " " + record.kind + " " + record.value];
  }

  function applyField(record, field, token) {
    if (field === "name") registry.rename(record, token);
    else if (field === "kind") record.kind = token;
    else if (field === "status") record.status = token;
    else record.value = token;
    domain.touch(record);
  }

  function update(tokens) {
    if (tokens.length !== 4) return ["ERR SYNTAX"];
    const rid = lexer.parseUnsigned(tokens[1], 1000000000);
    if (!rid.ok) return ["ERR BAD_ARG"];
    const record = registry.get(rid.value);
    if (record === null) return ["ERR NOT_FOUND"];
    if (record.status === domain.STATUS_ARCHIVED) return ["ERR ALREADY_ARCHIVED"];
    const field = tokens[2];
    if (!domain.FIELDS.includes(field)) return ["ERR BAD_FIELD"];
    let token = tokens[3];
    if (field === "name") {
      if (!lexer.validName(token)) return ["ERR BAD_NAME"];
      if (registry.find(token) !== null) return ["ERR DUP_NAME"];
    } else if (field === "kind") {
      if (!lexer.validKind(token)) return ["ERR BAD_KIND"];
    } else if (field === "status") {
      if (!domain.STATUSES.includes(token)) return ["ERR BAD_ARG"];
    } else if (token.includes(":")) {
      token = decodeSci(token);
      if (token === null) return ["ERR BAD_VALUE"];
    } else {
      const parsed = lexer.parseInteger(token, domain.VALUE_LIMIT);
      if (!parsed.ok) return ["ERR BAD_VALUE"];
      token = parsed.value;
    }
    const image = domain.snapshot(record);
    applyField(record, field, token);
    journal.record(record.rid, image);
    return ["OK UPDATE " + record.rid + " " + field + " " + token + " " + record.ops];
  }

  function remove(tokens) {
    if (tokens.length !== 2) return ["ERR SYNTAX"];
    const rid = lexer.parseUnsigned(tokens[1], 1000000000);
    if (!rid.ok) return ["ERR BAD_ARG"];
    const record = registry.get(rid.value);
    if (record === null) return ["ERR NOT_FOUND"];
    if (record.status === domain.STATUS_ARCHIVED) return ["ERR ALREADY_ARCHIVED"];
    const image = domain.snapshot(record);
    record.status = domain.STATUS_ARCHIVED;
    domain.touch(record);
    journal.record(rid.value, image);
    return ["OK REMOVE " + rid.value + " " + record.name];
  }

  function rollback(tokens) {
    if (tokens.length !== 2) return ["ERR SYNTAX"];
    const parsed = lexer.parseUnsigned(tokens[1], 64);
    if (!parsed.ok || parsed.value < 1) return ["ERR BAD_ARG"];
    if (journal.depth() < parsed.value) return ["ERR NO_HISTORY"];
    journal.pop(parsed.value).forEach((entry) => {
      if (entry.image === null) registry.drop(entry.rid);
      else registry.insert(domain.restore(entry.image));
    });
    return ["OK ROLLBACK " + parsed.value + " " + journal.depth()];
  }

  return { registry, journal, register, update, remove, rollback };
}

module.exports = { createOperations };
