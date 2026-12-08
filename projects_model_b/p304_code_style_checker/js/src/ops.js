"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function createOperations(registry, journal) {
  function checkpoint() {
    return journal.capture(registry.capture());
  }

  function register(tokens) {
    if (tokens.length !== 5) return ["ERR ARG_COUNT"];
    const idResult = lexer.decodeId(tokens[1]);
    if (idResult.error) return ["ERR " + idResult.error];
    const pathResult = lexer.decodePath(tokens[2]);
    if (pathResult.error) return ["ERR " + pathResult.error];
    const langResult = lexer.decodeLang(tokens[3]);
    if (langResult.error) return ["ERR " + langResult.error];
    const linesResult = lexer.decodeInt(tokens[4], 1, 1000000);
    if (linesResult.error) return ["ERR " + linesResult.error];
    if (registry.get(idResult.value) !== undefined) return ["ERR DUPLICATE"];
    checkpoint();
    registry.add(domain.createRecord(idResult.value, pathResult.value, langResult.value, linesResult.value));
    return [`OK REGISTER id=${idResult.value} path=${pathResult.value} lang=${langResult.value} lines=${linesResult.value}`];
  }

  function audit(tokens) {
    if (tokens.length !== 6) return ["ERR ARG_COUNT"];
    const idResult = lexer.decodeId(tokens[1]);
    if (idResult.error) return ["ERR " + idResult.error];
    const record = registry.get(idResult.value);
    if (record === undefined) return ["ERR NOT_FOUND"];
    const counts = [];
    for (const token of tokens.slice(2)) {
      const result = lexer.decodeInt(token, 0, 1000000);
      if (result.error) return ["ERR " + result.error];
      counts.push(result.value);
    }
    checkpoint();
    domain.applyAudit(record, counts);
    return [`OK AUDIT id=${idResult.value} score=${record.score} grade=${record.grade} status=${record.status}`];
  }

  function remove(tokens) {
    if (tokens.length !== 2) return ["ERR ARG_COUNT"];
    const idResult = lexer.decodeId(tokens[1]);
    if (idResult.error) return ["ERR " + idResult.error];
    if (registry.get(idResult.value) === undefined) return ["ERR NOT_FOUND"];
    checkpoint();
    registry.remove(idResult.value);
    return [`OK REMOVE id=${idResult.value}`];
  }

  function rollback(tokens) {
    if (tokens.length !== 2) return ["ERR ARG_COUNT"];
    const label = tokens[1];
    const state = journal.restore(label);
    if (state === undefined) return ["ERR SNAPSHOT"];
    checkpoint();
    registry.restore(state);
    return [`OK ROLLBACK snapshot=${label} files=${registry.count()}`];
  }

  return { register, audit, remove, rollback };
}

module.exports = { createOperations };
