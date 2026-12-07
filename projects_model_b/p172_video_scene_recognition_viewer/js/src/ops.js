"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");

const MUTATIONS = new Set(["REGISTER", "UPDATE", "REMOVE", "ROLLBACK"]);

function createOperationEngine(registry, journal) {
  function handle(command, tokens) {
    const fields = lexer.parseFields(tokens);
    if (fields === null) {
      return { ok: false, line: "ERR SYNTAX" };
    }
    if (command === "REGISTER") {
      return applyRegister(fields);
    }
    if (command === "UPDATE") {
      return applyUpdate(fields);
    }
    if (command === "REMOVE") {
      return applyRemove(fields);
    }
    if (command === "ROLLBACK") {
      return applyRollback(fields);
    }
    return { ok: false, line: "ERR CMD" };
  }

  function applyRegister(fields) {
    const wanted = new Set(["id", "start", "end", "score", "label"]);
    if (!lexer.noExtraFields(fields, wanted) || Object.keys(fields).length !== 5) {
      return { ok: false, line: "ERR ARG" };
    }
    if (!lexer.validIdent(fields.id, 32) || !lexer.validIdent(fields.label, 24)) {
      return { ok: false, line: "ERR ARG" };
    }
    const start = lexer.parseBounded(fields.start, domain.MIN_START, domain.MAX_END);
    const end = lexer.parseBounded(fields.end, domain.MIN_START, domain.MAX_END);
    const score = lexer.parseBounded(fields.score, domain.MIN_SCORE, domain.MAX_SCORE);
    if (start === null || end === null || score === null) {
      return { ok: false, line: "ERR ARG" };
    }
    const scene = domain.buildScene(fields.id, start, end, score, fields.label);
    if (domain.validateScene(scene) !== null) {
      return { ok: false, line: "ERR RANGE" };
    }
    if (registry.get(fields.id) !== undefined) {
      return { ok: false, line: "ERR DUP" };
    }
    journal.record("REGISTER", registry);
    registry.add(scene);
    return { ok: true, line: metrics.renderScene("OK REGISTER", scene) };
  }

  function applyUpdate(fields) {
    const allowed = new Set(["id", "start", "end", "score", "label"]);
    const keys = Object.keys(fields);
    if (!lexer.noExtraFields(fields, allowed) || !Object.prototype.hasOwnProperty.call(fields, "id")) {
      return { ok: false, line: "ERR ARG" };
    }
    if (keys.length === 1) {
      return { ok: false, line: "ERR ARG" };
    }
    if (!lexer.validIdent(fields.id, 32)) {
      return { ok: false, line: "ERR ARG" };
    }
    const old = registry.get(fields.id);
    if (old === undefined) {
      return { ok: false, line: "ERR NOTFOUND" };
    }
    let start = old.start;
    let end = old.end;
    let score = old.score;
    let label = old.label;
    if (Object.prototype.hasOwnProperty.call(fields, "start")) {
      start = lexer.parseBounded(fields.start, domain.MIN_START, domain.MAX_END);
    }
    if (Object.prototype.hasOwnProperty.call(fields, "end")) {
      end = lexer.parseBounded(fields.end, domain.MIN_START, domain.MAX_END);
    }
    if (Object.prototype.hasOwnProperty.call(fields, "score")) {
      score = lexer.parseBounded(fields.score, domain.MIN_SCORE, domain.MAX_SCORE);
    }
    if (Object.prototype.hasOwnProperty.call(fields, "label")) {
      label = fields.label;
    }
    if (start === null || end === null || score === null || !lexer.validIdent(label, 24)) {
      return { ok: false, line: "ERR ARG" };
    }
    const scene = domain.buildScene(fields.id, start, end, score, label);
    if (domain.validateScene(scene) !== null) {
      return { ok: false, line: "ERR RANGE" };
    }
    journal.record("UPDATE", registry);
    registry.replace(scene);
    return { ok: true, line: metrics.renderScene("OK UPDATE", scene) };
  }

  function applyRemove(fields) {
    if (Object.keys(fields).length !== 1 || !Object.prototype.hasOwnProperty.call(fields, "id")) {
      return { ok: false, line: "ERR ARG" };
    }
    if (!lexer.validIdent(fields.id, 32)) {
      return { ok: false, line: "ERR ARG" };
    }
    if (registry.get(fields.id) === undefined) {
      return { ok: false, line: "ERR NOTFOUND" };
    }
    journal.record("REMOVE", registry);
    registry.remove(fields.id);
    return { ok: true, line: "OK REMOVE id=" + fields.id };
  }

  function applyRollback(fields) {
    if (Object.keys(fields).length !== 1 || !Object.prototype.hasOwnProperty.call(fields, "n")) {
      return { ok: false, line: "ERR ARG" };
    }
    const steps = lexer.parseBounded(fields.n, 0, 1000000);
    if (steps === null) {
      return { ok: false, line: "ERR ARG" };
    }
    const applied = journal.rewind(registry, steps);
    return { ok: true, line: `OK ROLLBACK applied=${applied} history=${journal.depth()}` };
  }

  return { handle };
}

module.exports = { createOperationEngine, MUTATIONS };
