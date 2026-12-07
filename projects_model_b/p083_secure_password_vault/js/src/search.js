"use strict";

const { ensureKeys, isValidVault, parseInteger, LexError } = require("./lexer");
const { isGradeValid } = require("./domain");

const SORTS = new Set(["id", "strength", "service"]);

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function resolveFilter(args) {
  ensureKeys(args, [], ["vault", "min_strength", "grade", "sort", "limit"]);
  const vault = args.vault;
  if (vault !== undefined && !isValidVault(vault)) {
    throw new LexError("ARG");
  }
  const minStrength = parseInteger(args.min_strength === undefined ? "0" : args.min_strength, 0, 10000);
  const grade = args.grade;
  if (grade !== undefined && !isGradeValid(grade)) {
    throw new LexError("ARG");
  }
  const order = args.sort === undefined ? "id" : args.sort;
  if (!SORTS.has(order)) {
    throw new LexError("ARG");
  }
  const limit = parseInteger(args.limit === undefined ? "100" : args.limit, 1, 100);
  return { vault, minStrength, grade, order, limit };
}

function selectEntries(entries, vault, minStrength, grade, order, limit) {
  const chosen = entries.filter((entry) => {
    if (vault !== undefined && entry.vault !== vault) {
      return false;
    }
    if (entry.strength < minStrength) {
      return false;
    }
    return grade === undefined || entry.grade === grade;
  });
  if (order === "strength") {
    chosen.sort((left, right) => (right.strength - left.strength)
      || compareText(left.ident, right.ident));
  } else if (order === "service") {
    chosen.sort((left, right) => compareText(left.service, right.service)
      || compareText(left.ident, right.ident));
  } else {
    chosen.sort((left, right) => compareText(left.ident, right.ident));
  }
  return chosen.slice(0, limit);
}

function topEntries(entries, count) {
  const ranked = entries.slice().sort((left, right) => (right.strength - left.strength)
    || compareText(left.ident, right.ident));
  return ranked.slice(0, count);
}

function entryLine(entry) {
  return `ENTRY id=${entry.ident} vault=${entry.vault} service=${entry.service} `
    + `strength=${entry.strength} grade=${entry.grade} version=${entry.version}`;
}

function renderFilter(entries, filter) {
  const matches = selectEntries(
    entries,
    filter.vault,
    filter.minStrength,
    filter.grade,
    filter.order,
    filter.limit,
  );
  const lines = matches.map(entryLine);
  lines.push(`COUNT ${matches.length}`);
  return lines;
}

module.exports = {
  resolveFilter,
  selectEntries,
  topEntries,
  entryLine,
  renderFilter,
};
