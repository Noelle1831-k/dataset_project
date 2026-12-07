"use strict";

const { ProtocolError, parseInteger } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { buildDocument, updateDocument, classify } = require("./domain");
const { formatSource, summarize, renderFormat, renderLeaderboard } = require("./metrics");
const { selectDocuments, rankDocuments, takeTop } = require("./search");

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function required(ident) {
    const record = registry.find(ident);
    if (!record) throw new ProtocolError("NOT_FOUND");
    return record;
  }

  function register(ident, lang, indent, code) {
    let record;
    try {
      record = buildDocument(ident, lang, indent, code);
      registry.add(record);
    } catch (error) {
      throw new ProtocolError(error.message === "exists" ? "EXISTS" : "ARG");
    }
    journal.forget(ident);
    return record;
  }

  function update(ident, code, indent) {
    const current = required(ident);
    const candidate = {
      ...current, ident: current.ident, lang: current.lang, indent: current.indent,
      code: current.code, revision: current.revision, status: current.status,
      score: current.score, lines: current.lines, depth: current.depth, grade: current.grade,
    };
    try {
      updateDocument(candidate, code, indent);
    } catch (error) {
      throw new ProtocolError("ARG");
    }
    journal.record(current);
    registry.put(candidate);
    return candidate;
  }

  function formatDocument(ident) {
    const current = required(ident);
    const candidate = {
      ...current, ident: current.ident, lang: current.lang, indent: current.indent,
      code: current.code, revision: current.revision, status: current.status,
      score: current.score, lines: current.lines, depth: current.depth, grade: current.grade,
    };
    const rendered = formatSource(candidate.code, candidate.indent);
    candidate.lines = rendered.lines.length;
    candidate.depth = rendered.depth;
    candidate.score = rendered.score;
    candidate.status = "FORMATTED";
    candidate.grade = classify(candidate.score);
    candidate.revision += 1;
    journal.record(current);
    registry.put(candidate);
    return { record: candidate, rendered: rendered.lines };
  }

  function remove(ident) {
    const current = required(ident);
    const removed = {
      ...current, ident: current.ident, lang: current.lang, indent: current.indent,
      code: current.code, revision: current.revision + 1, status: current.status,
      score: current.score, lines: current.lines, depth: current.depth, grade: current.grade,
    };
    journal.record(current);
    registry.remove(ident);
    return removed;
  }

  function rollback(ident, steps) {
    let target;
    try {
      target = journal.rewind(ident, steps);
    } catch (error) {
      throw new ProtocolError("RANGE");
    }
    const current = registry.find(ident);
    target.revision = current ? current.revision + 1 : target.revision + 1;
    registry.put(target);
    return { record: target, steps };
  }

  function leaderboard(limit, lang, grade) {
    const rows = selectDocuments(registry.all(), lang, grade);
    const stats = summarize(rows);
    const shown = takeTop(rankDocuments(rows), limit);
    return renderLeaderboard(shown, stats);
  }

  return { registry, journal, register, update, formatDocument, remove, rollback, leaderboard };
}

function parseSteps(value) {
  return parseInteger(value, 1, 8);
}

module.exports = { createOperationEngine, parseSteps };
