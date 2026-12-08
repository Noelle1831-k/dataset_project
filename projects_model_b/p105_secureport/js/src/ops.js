'use strict';

const { FIELDS, makeEntry, applyUpdate } = require('./domain');
const { normalize, parseIntStrict, parseRollback, parseLimit } = require('./lexer');
const { filterEntries, leaderboard } = require('./search');
const { buildReport } = require('./metrics');

function formatEntry(entry) {
  const state = entry.active ? 'active' : 'removed';
  return `ENTRY id=${entry.ident} port=${entry.port} proto=${entry.proto} peer=${entry.peer} tier=${entry.tier} risk=${entry.risk} status=${state}`;
}

function createOperations(repository, journal) {
  function _register(tokens) {
    if (tokens.length !== 6) return { ok: false, lines: ['ERR SYNTAX'] };
    const port = parseIntStrict(tokens[1], 0, 65535);
    const risk = parseIntStrict(tokens[5], 0, 1000);
    const entry = makeEntry(tokens[0], port, tokens[2], tokens[3], tokens[4], risk);
    if (entry === null) return { ok: false, lines: ['ERR BAD_ARG'] };
    if (repository.contains(entry.ident)) return { ok: false, lines: ['ERR DUPLICATE'] };
    const before = repository.snapshot();
    repository.add(entry);
    journal.recordState('REGISTER', before);
    return { ok: true, lines: [`OK REGISTER id=${entry.ident}`] };
  }

  function _update(tokens) {
    if (tokens.length !== 3) return { ok: false, lines: ['ERR SYNTAX'] };
    const entry = repository.get(tokens[0]);
    if (entry === undefined || !entry.active) return { ok: false, lines: ['ERR NOT_FOUND'] };
    const field = normalize(tokens[1]);
    const before = repository.snapshot();
    if (!FIELDS.includes(field) || !applyUpdate(entry, field, tokens[2])) {
      return { ok: false, lines: ['ERR BAD_ARG'] };
    }
    journal.recordState('UPDATE', before);
    return { ok: true, lines: [`OK UPDATE id=${entry.ident} ${field}=${entry[field.toLowerCase()]}`] };
  }

  function _remove(tokens) {
    if (tokens.length !== 1) return { ok: false, lines: ['ERR SYNTAX'] };
    const before = repository.snapshot();
    if (!repository.remove(tokens[0])) return { ok: false, lines: ['ERR NOT_FOUND'] };
    journal.recordState('REMOVE', before);
    return { ok: true, lines: [`OK REMOVE id=${tokens[0]}`] };
  }

  function _rollback(tokens) {
    const steps = parseRollback(tokens);
    if (steps === null) return { ok: false, lines: ['ERR BAD_ARG'] };
    const applied = journal.rollback(repository, steps);
    if (applied === null) return { ok: false, lines: ['ERR EMPTY'] };
    return { ok: true, lines: [`OK ROLLBACK applied=${applied}`] };
  }

  function _filter(tokens) {
    if (tokens.length !== 3) return { ok: false, lines: ['ERR SYNTAX'] };
    const rows = filterEntries(repository.all(), tokens[0], tokens[1], tokens[2]);
    if (rows === null) return { ok: false, lines: ['ERR BAD_ARG'] };
    const lines = rows.map(formatEntry);
    lines.push(`FILTER count=${rows.length}`);
    return { ok: true, lines };
  }

  function _leaderboard(tokens) {
    const limit = parseLimit(tokens);
    if (limit === false) return { ok: false, lines: ['ERR BAD_ARG'] };
    const rows = leaderboard(repository.active(), limit === null ? 5 : limit);
    const lines = rows.map((entry, index) => `RANK rank=${index + 1} id=${entry.ident} risk=${entry.risk}`);
    lines.push(`LEADERBOARD count=${rows.length}`);
    return { ok: true, lines };
  }

  function _report(tokens) {
    if (tokens.length !== 0) return { ok: false, lines: ['ERR SYNTAX'] };
    return { ok: true, lines: [buildReport(repository.active())] };
  }

  function handle(command, tokens) {
    if (command === 'REGISTER') return _register(tokens);
    if (command === 'UPDATE') return _update(tokens);
    if (command === 'REMOVE') return _remove(tokens);
    if (command === 'ROLLBACK') return _rollback(tokens);
    if (command === 'FILTER') return _filter(tokens);
    if (command === 'LEADERBOARD') return _leaderboard(tokens);
    if (command === 'REPORT') return _report(tokens);
    return { ok: false, lines: ['ERR UNKNOWN_CMD'] };
  }

  return { handle };
}

module.exports = { createOperations, formatEntry };
