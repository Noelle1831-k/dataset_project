"use strict";

const { DomainError, validateSport } = require("./domain");

function collectSportRows(registry, sport) {
  const rows = [];
  for (const athlete of registry.athletes.values()) {
    if (athlete.sport !== sport || athlete.records.size === 0) {
      continue;
    }
    let best = -1;
    let total = 0;
    for (const record of athlete.records.values()) {
      total += record.score;
      if (record.score > best) {
        best = record.score;
      }
    }
    rows.push({
      athlete: athlete.athleteId,
      best,
      total,
      games: athlete.records.size,
    });
  }
  return rows;
}

function orderRows(rows) {
  return rows.sort((left, right) => {
    if (left.best !== right.best) {
      return right.best - left.best;
    }
    if (left.total !== right.total) {
      return right.total - left.total;
    }
    return left.athlete < right.athlete ? -1 : (left.athlete > right.athlete ? 1 : 0);
  });
}

function createRankingService(registry) {
  function leaderboard(sport, limit) {
    validateSport(sport);
    const rows = collectSportRows(registry, sport);
    if (rows.length === 0) {
      throw new DomainError("EMPTY");
    }
    const ordered = orderRows(rows);
    return { total: ordered.length, rows: ordered.slice(0, limit) };
  }

  return { leaderboard };
}

module.exports = { createRankingService, collectSportRows, orderRows };
