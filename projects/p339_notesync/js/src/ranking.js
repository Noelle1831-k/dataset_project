"use strict";

// Deterministic integer scoring and top-K ranking with stable tie-breaking.

const parser = require("./parser");
const query = require("./query");

function scoreOf(note) {
  let total = note.rev * 50;
  total += note.body.length * 2;
  total += note.tag.length * 5;
  total += note.versions.length * 7;
  return total;
}

function ranked(st, tag, limit) {
  const candidates = query.filterNotes(st, tag);
  const decorated = candidates.map((note) => [note, scoreOf(note)]);
  decorated.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    return left[0].id < right[0].id ? -1 : left[0].id > right[0].id ? 1 : 0;
  });
  if (limit < decorated.length) {
    return decorated.slice(0, limit);
  }
  return decorated;
}

function handleRank(st, argv) {
  if (argv.length !== 2) {
    return ["ERR ARG"];
  }
  const [tag, rawK] = argv;
  if (tag !== "*" && !parser.validIdent(tag, 16)) {
    return ["ERR ARG"];
  }
  const limit = parser.parseUint(rawK, 1000000);
  if (limit === null) {
    return ["ERR ARG"];
  }
  const picked = ranked(st, tag, limit);
  if (picked.length === 0) {
    return ["RANK EMPTY"];
  }
  const out = [];
  let pos = 0;
  for (const entry of picked) {
    pos += 1;
    out.push(`RANK ${pos} ${entry[0].id} ${entry[1]}`);
  }
  out.push(`RANK END ${picked.length}`);
  return out;
}

module.exports = { scoreOf, ranked, handleRank };
