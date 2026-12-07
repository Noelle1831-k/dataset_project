"use strict";

const {
  STATUS_READ,
  STATUS_READING,
  entryPct,
  statusName,
} = require("./domain");

function userStats(repository, user) {
  const profile = repository.getProfile(user);
  const entries = repository.entriesFor(user);
  let pages = 0;
  let total = 0;
  let read = 0;
  let reading = 0;
  let want = 0;
  for (const entry of entries) {
    pages += entry.pages;
    total += entry.total;
    if (entry.status === STATUS_READ) read += 1;
    else if (entry.status === STATUS_READING) reading += 1;
    else want += 1;
  }
  const pct = total > 0 ? Math.floor((pages * 100) / total) : 0;
  const goalPct = Math.floor((pages * 100) / profile.goal);
  const mean = entries.length > 0 ? Math.floor(pages / entries.length) : 0;
  const ordered = entries.map((entry) => entry.pages).sort((a, b) => a - b);
  let median = 0;
  if (ordered.length > 0) {
    const middle = Math.floor(ordered.length / 2);
    median = ordered.length % 2 === 1
      ? ordered[middle]
      : Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
  }
  const score = pages * 100 + read * 20 + goalPct;
  return { books: entries.length, read, reading, want, pages, total, pct, goalPct, mean, median, score };
}

function renderUser(user, stats) {
  return `OK REPORT user=${user} books=${stats.books} read=${stats.read} reading=${stats.reading} want=${stats.want} pages=${stats.pages} total=${stats.total} pct=${stats.pct} goal_pct=${stats.goalPct} mean=${stats.mean} median=${stats.median} score=${stats.score}`;
}

function renderRow(entry) {
  return `ROW book=${entry.book} title=${entry.title} state=${statusName(entry.status)} progress=${entry.pages}/${entry.total} pct=${entryPct(entry)}`;
}

function renderRank(rank, profile, stats) {
  return `RANK rank=${rank} user=${profile.user} books=${stats.books} pages=${stats.pages} read=${stats.read} score=${stats.score}`;
}

module.exports = { userStats, renderUser, renderRow, renderRank };
