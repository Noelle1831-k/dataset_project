"use strict";

const lexer = require("./lexer");
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createOperationEngine() {
  const reg = createRegistry();
  const journal = createJournal();

  function define(fields) {
    lexer.requireFields(fields, ["suite", "kind", "cases", "coverage"]);
    const sid = lexer.parseId(fields.suite);
    if (reg.has(sid)) throw new domain.DomainError("ARG");
    const suite = domain.createSuite(
      sid, fields.kind,
      lexer.parseInteger(fields.cases, 1, 100000),
      lexer.parseInteger(fields.coverage, 0, 10000));
    journal.record(reg.snapshot(), "DEFINE " + sid);
    reg.add(suite);
    return ["OK DEFINE " + sid + " total=" + reg.count()];
  }

  function update(fields) {
    lexer.requireSubset(fields, ["suite", "cases", "coverage"]);
    if (!Object.prototype.hasOwnProperty.call(fields, "suite") || Object.keys(fields).length === 1) {
      throw new lexer.LexError("SYNTAX");
    }
    const sid = lexer.parseId(fields.suite);
    const suite = reg.get(sid);
    if (suite === undefined) throw new domain.DomainError("NOT_FOUND");
    const cases = Object.prototype.hasOwnProperty.call(fields, "cases")
      ? lexer.parseInteger(fields.cases, 1, 100000) : undefined;
    const coverage = Object.prototype.hasOwnProperty.call(fields, "coverage")
      ? lexer.parseInteger(fields.coverage, 0, 10000) : undefined;
    journal.record(reg.snapshot(), "UPDATE " + sid);
    domain.updateSuite(suite, cases, coverage);
    return ["OK UPDATE " + sid + " cases=" + suite.cases + " coverage=" + suite.coverage];
  }

  function remove(fields) {
    lexer.requireFields(fields, ["suite"]);
    const sid = lexer.parseId(fields.suite);
    if (!reg.has(sid)) throw new domain.DomainError("NOT_FOUND");
    journal.record(reg.snapshot(), "REMOVE " + sid);
    reg.remove(sid);
    return ["OK REMOVE " + sid + " total=" + reg.count()];
  }

  function rollback(fields) {
    lexer.requireFields(fields, ["steps"]);
    const steps = lexer.parseInteger(fields.steps, 1, 64);
    if (journal.isEmpty()) throw new domain.DomainError("EMPTY");
    const outcome = journal.rewind(steps);
    reg.restore(outcome.rows);
    return ["OK ROLLBACK steps=" + outcome.actual + " total=" + reg.count()];
  }

  return { reg, journal, define, update, remove, rollback };
}

module.exports = { createOperationEngine };
