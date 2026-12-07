"use strict";

const { entryPct } = require("./domain");
const metrics = require("./metrics");

function compareText(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function compareEntries(left, right, sortKey, descending) {
  let a;
  let b;
  if (sortKey === "title") {
    a = left.title;
    b = right.title;
  } else if (sortKey === "progress") {
    a = entryPct(left);
    b = entryPct(right);
    if (a === b) {
      a = left.pages;
      b = right.pages;
    }
  } else {
    a = left.book;
    b = right.book;
  }
  if (a !== b) {
    const result = a < b ? -1 : 1;
    return descending ? -result : result;
  }
  return compareText(left.book, right.book);
}

function filterEntries(repository, user, state, minimum, sortKey, descending) {
  const rows = repository.entriesFor(user).filter((entry) => {
    if (state !== null && entry.status !== state) return false;
    return entry.pages >= minimum;
  });
  rows.sort((left, right) => compareEntries(left, right, sortKey, descending));
  return rows;
}

function leaderboard(repository, top) {
  const rows = repository.allProfiles().map((profile) => ({
    profile,
    stats: metrics.userStats(repository, profile.user),
  }));
  rows.sort((left, right) => {
    if (left.stats.score !== right.stats.score) {
      return right.stats.score - left.stats.score;
    }
    if (left.stats.read !== right.stats.read) {
      return right.stats.read - left.stats.read;
    }
    return compareText(left.profile.user, right.profile.user);
  });
  return rows.slice(0, top);
}

module.exports = { filterEntries, leaderboard };
