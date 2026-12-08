"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function prepareFilter(fields) {
  lexer.requireOnly(fields, ["min_size", "max_size", "name", "prefix", "hash", "limit"]);
  const low = fields.min_size === undefined ? 0 : lexer.parseUint(fields.min_size, 0, domain.MAX_SIZE);
  const high = fields.max_size === undefined ? domain.MAX_SIZE : lexer.parseUint(fields.max_size, 0, domain.MAX_SIZE);
  if (low > high) throw new lexer.ProtocolError("ERR RANGE");
  const name = fields.name === undefined ? null : domain.validName(fields.name);
  const prefix = fields.prefix === undefined ? null : lexer.checkText(fields.prefix, domain.NAME_CHARS, 1, 16);
  const hash = fields.hash === undefined ? null : domain.validHash(fields.hash);
  const limit = fields.limit === undefined ? 20 : lexer.parseUint(fields.limit, 1, domain.MAX_LIMIT);
  return { low, high, name, prefix, hash, limit };
}

function filterRecords(records, criteria) {
  return records.filter((record) => {
    if (record.size < criteria.low || record.size > criteria.high) return false;
    if (criteria.name !== null && record.name !== criteria.name) return false;
    if (criteria.prefix !== null && !record.name.startsWith(criteria.prefix)) return false;
    if (criteria.hash !== null && record.hash !== criteria.hash) return false;
    return true;
  }).sort((a, b) => b.size - a.size || domain.compareText(a.name, b.name) || domain.compareText(a.id, b.id));
}

function buildGroups(records) {
  const buckets = new Map();
  for (const record of records) {
    const key = `${record.size}:${record.hash}`;
    if (!buckets.has(key)) buckets.set(key, []);
    buckets.get(key).push(record);
  }
  const groups = [];
  for (const members of buckets.values()) {
    if (members.length < 2) continue;
    const size = members[0].size;
    const hash = members[0].hash;
    const files = domain.sortFiles(members);
    groups.push({ size, hash, count: files.length, reclaim: size * (files.length - 1), keep: files[0].id, files });
  }
  groups.sort((a, b) => b.reclaim - a.reclaim || b.size - a.size || domain.compareText(a.hash, b.hash));
  return groups;
}

function totals(groups) {
  let duplicates = 0;
  let reclaim = 0;
  for (const group of groups) {
    duplicates += group.count - 1;
    reclaim += group.reclaim;
  }
  return { duplicates, reclaim };
}

function topGroups(groups, top) {
  return groups.slice(0, top);
}

module.exports = { prepareFilter, filterRecords, buildGroups, totals, topGroups };
