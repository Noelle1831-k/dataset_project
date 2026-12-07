'use strict';

const dom = require('./domain');
const lexer = require('./lexer');
const metrics = require('./metrics');

const FILTER_KEYS = ['fmt', 'status', 'src', 'dst', 'mincues', 'maxcues', 'by', 'k'];
const SORT_FIELDS = ['id', 'cues', 'chars', 'cost', 'coverage'];

function predicate(project, fields) {
  if (fields.fmt !== undefined && project.fmt !== fields.fmt) return false;
  if (fields.status !== undefined && project.status !== fields.status) return false;
  if (fields.src !== undefined && project.src !== fields.src) return false;
  if (fields.dst !== undefined && project.dst !== fields.dst) return false;
  if (fields.mincues !== undefined && project.cues < fields.mincues) return false;
  if (fields.maxcues !== undefined && project.cues > fields.maxcues) return false;
  return true;
}

function compare(a, b, by) {
  if (by === 'id') {
    if (a.pid < b.pid) return -1;
    if (a.pid > b.pid) return 1;
    return 0;
  }
  const diff = b[by] - a[by];
  if (diff !== 0) return diff;
  if (a.pid < b.pid) return -1;
  if (a.pid > b.pid) return 1;
  return 0;
}

function filterProjects(registry, fields) {
  lexer.hasOnly(fields, FILTER_KEYS);
  const fmt = fields.fmt === undefined ? null : lexer.parseEnum(fields.fmt, dom.FORMATS);
  const status = fields.status === undefined
    ? null : lexer.parseEnum(fields.status, dom.STATUSES);
  const src = fields.src === undefined ? null : lexer.parseEnum(fields.src, dom.LANGS);
  const dst = fields.dst === undefined ? null : lexer.parseEnum(fields.dst, dom.LANGS);
  const by = fields.by === undefined ? 'id' : lexer.parseEnum(fields.by, SORT_FIELDS);
  const limit = fields.k === undefined ? null : lexer.parseIntField(fields.k, 1, 1000);
  const low = fields.mincues === undefined
    ? null : lexer.parseIntField(fields.mincues, 0, dom.MAX_CUES);
  const high = fields.maxcues === undefined
    ? null : lexer.parseIntField(fields.maxcues, 0, dom.MAX_CUES);
  if (low !== null && high !== null && low > high) {
    throw new lexer.LexError('RANGE');
  }
  const active = {};
  if (fmt !== null) active.fmt = fmt;
  if (status !== null) active.status = status;
  if (src !== null) active.src = src;
  if (dst !== null) active.dst = dst;
  if (low !== null) active.mincues = low;
  if (high !== null) active.maxcues = high;
  let matched = registry.allSorted().filter((p) => predicate(p, active));
  matched.sort((a, b) => compare(a, b, by));
  if (limit !== null) matched = matched.slice(0, limit);
  const lines = matched.map((p) => metrics.renderRow(p));
  lines.push(`COUNT n=${matched.length}`);
  return lines;
}

function leaderboard(registry, fields) {
  lexer.hasOnly(fields, ['k', 'by']);
  const by = lexer.parseEnum(fields.by, SORT_FIELDS);
  if (by === 'id') throw new lexer.LexError('ARG');
  const limit = lexer.parseIntField(fields.k, 1, 500);
  const ranked = registry.allSorted()
    .sort((a, b) => compare(a, b, by))
    .slice(0, limit);
  const lines = ranked.map((p, pos) => `RANK n=${pos + 1} id=${p.pid} value=${p[by]}`);
  if (lines.length === 0) lines.push('RANK none=1');
  return lines;
}

module.exports = { filterProjects, leaderboard, predicate, SORT_FIELDS };
