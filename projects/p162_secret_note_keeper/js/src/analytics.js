"use strict";

function meanPrio(total, count) {
  if (count === 0) {
    return "-";
  }
  return String(Math.floor(total / count));
}

function medianPrio(values) {
  if (values.length === 0) {
    return "-";
  }
  const ordered = values.slice().sort((a, b) => a - b);
  return String(ordered[Math.floor((ordered.length - 1) / 2)]);
}

function topBook(vault) {
  let best = "-";
  let bestCount = 0;
  const ids = Array.from(vault.books.keys()).sort();
  for (const bid of ids) {
    const count = vault.bookActiveCount(bid);
    if (count > bestCount) {
      best = bid;
      bestCount = count;
    }
  }
  return { book: best, count: bestCount };
}

function opStats(vault, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARG"];
  }
  const active = vault.activeNotes();
  let totalPrio = 0;
  let totalBytes = 0;
  let longest = 0;
  const prios = [];
  for (const note of active) {
    totalPrio += note.prio;
    prios.push(note.prio);
    const size = note.size();
    totalBytes += size;
    if (size > longest) {
      longest = size;
    }
  }
  const deleted = vault.notes.size - active.length;
  const top = topBook(vault);
  const row = "STATS " + vault.books.size + " " + active.length + " " + deleted + " " +
    totalPrio + " " + meanPrio(totalPrio, active.length) + " " + medianPrio(prios) + " " +
    longest + " " + totalBytes + " " + top.book + " " + top.count;
  return [row];
}

module.exports = { meanPrio, medianPrio, topBook, opStats };
