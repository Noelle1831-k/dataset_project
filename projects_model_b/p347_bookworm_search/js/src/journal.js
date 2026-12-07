"use strict";

const { LexError } = require("./lexer");

function createJournal() {
  const entries = [];
  let seq = 0;

  function record(op, bid, before) {
    seq += 1;
    entries.push({ seq: seq, op: op, bid: bid, before: before });
    return seq;
  }

  function pending() {
    return entries.length;
  }

  function replay(repo, steps) {
    if (entries.length === 0) throw new LexError("EMPTY", "journal");
    const lines = [];
    let applied = 0;
    while (applied < steps && entries.length > 0) {
      const entry = entries.pop();
      const bid = entry.bid;
      const before = entry.before;
      if (entry.op === "REGISTER") {
        if (repo.get(bid) !== undefined) repo.remove(bid);
      } else if (entry.op === "REMOVE") {
        if (before !== null && repo.get(bid) === undefined) repo.add(before);
      } else if (entry.op === "UPDATE") {
        if (before !== null && repo.get(bid) !== undefined) repo.replace(before);
      }
      lines.push("UNDO " + entry.seq + "|" + entry.op + "|" + bid);
      applied += 1;
    }
    return { applied: applied, lines: lines };
  }

  function history(limit) {
    const cap = limit || 32;
    return entries.slice(-cap).map((e) => e.seq + "|" + e.op + "|" + e.bid);
  }

  return { record, pending, replay, history };
}

module.exports = { createJournal };
