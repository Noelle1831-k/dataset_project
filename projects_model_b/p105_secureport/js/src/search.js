'use strict';

const { normalize, parseIntStrict } = require('./lexer');

const OPERATORS = ['=', '>=', '<=', '>', '<'];
const FIELDS = ['PORT', 'PROTO', 'PEER', 'TIER', 'RISK', 'STATUS'];

function readField(entry, field) {
  if (field === 'PORT') return entry.port;
  if (field === 'PROTO') return entry.proto.toLowerCase();
  if (field === 'PEER') return entry.peer;
  if (field === 'TIER') return entry.tier.toLowerCase();
  if (field === 'RISK') return entry.risk;
  if (field === 'STATUS') return entry.active ? 'active' : 'removed';
  return null;
}

function decodeTarget(field, raw) {
  if (field === 'PORT' || field === 'RISK') return parseIntStrict(raw, -1000000, 1000000);
  if (field === 'PROTO' || field === 'TIER' || field === 'STATUS') return normalize(raw).toLowerCase();
  return raw;
}

function matches(actual, operator, target) {
  if (operator === '=') return actual === target;
  if (operator === '>=') return actual >= target;
  if (operator === '<=') return actual <= target;
  if (operator === '>') return actual > target;
  return actual < target;
}

function filterEntries(entries, rawField, operator, rawValue) {
  const field = normalize(rawField);
  if (!FIELDS.includes(field) || !OPERATORS.includes(operator)) return null;
  const target = decodeTarget(field, rawValue);
  if (target === null) return null;
  return entries
    .filter((entry) => matches(readField(entry, field), operator, target))
    .sort((left, right) => (left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0));
}

function leaderboard(entries, limit) {
  const ordered = entries.slice().sort((left, right) => {
    if (left.risk !== right.risk) return right.risk - left.risk;
    if (left.port !== right.port) return left.port - right.port;
    return left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0;
  });
  return limit < 0 ? [] : ordered.slice(0, limit);
}

module.exports = { OPERATORS, FIELDS, filterEntries, leaderboard };
