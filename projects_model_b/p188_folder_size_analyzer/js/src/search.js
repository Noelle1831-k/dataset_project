"use strict";

const { MAX_SIZE, ERR_BAD_ARG, decodeInt, requireKeys, validId } = require("./lexer");
const { ROOT } = require("./domain");

function compareFolders(left, right) {
  if (left.size !== right.size) {
    return right.size - left.size;
  }
  if (left.files !== right.files) {
    return right.files - left.files;
  }
  if (left.fid === right.fid) {
    return 0;
  }
  return left.fid < right.fid ? -1 : 1;
}

function collectFilter(registry, args) {
  const surface = requireKeys(args, [], ["parent", "min", "max"]);
  if (surface) {
    return { ok: false, rows: [], error: surface };
  }
  const parent = args.parent;
  const lo = decodeInt(args.min === undefined ? "0" : args.min, MAX_SIZE);
  const hi = decodeInt(args.max === undefined ? String(MAX_SIZE) : args.max, MAX_SIZE);
  if (lo === null || hi === null || lo > hi) {
    return { ok: false, rows: [], error: ERR_BAD_ARG };
  }
  if (parent !== undefined && parent !== ROOT && !validId(parent)) {
    return { ok: false, rows: [], error: ERR_BAD_ARG };
  }
  const rows = registry.entries(parent)
    .filter((folder) => lo <= folder.size && folder.size <= hi)
    .sort(compareFolders);
  return { ok: true, rows, error: null };
}

function shareBasisPoints(size, total) {
  if (total === 0) {
    return 0;
  }
  const whole = Math.floor(size / total);
  let remainder = size - whole * total;
  let share = whole * 10000;
  for (let place = 1000; place >= 1; place /= 10) {
    remainder *= 10;
    const digit = Math.floor(remainder / total);
    share += digit * place;
    remainder -= digit * total;
  }
  return share;
}

function collectLeaderboard(registry, args) {
  const surface = requireKeys(args, [], ["k"]);
  if (surface) {
    return { ok: false, ranked: [], limit: 0, error: surface };
  }
  const limit = decodeInt(args.k === undefined ? "10" : args.k, 256);
  if (limit === null || limit < 1) {
    return { ok: false, ranked: [], limit: 0, error: ERR_BAD_ARG };
  }
  const total = registry.totalBytes();
  const rows = registry.entries().sort(compareFolders).slice(0, limit);
  const ranked = rows.map((folder, index) => ({
    rank: index + 1,
    folder,
    share: shareBasisPoints(folder.size, total),
  }));
  return { ok: true, ranked, limit, error: null };
}

module.exports = { compareFolders, collectFilter, collectLeaderboard, shareBasisPoints };
