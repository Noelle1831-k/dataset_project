"use strict";

function meanFloor(total, count) {
  return count > 0 ? Math.floor(total / count) : 0;
}

function medianValue(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const low = ordered[Math.floor((ordered.length - 1) / 2)];
  const high = ordered[Math.floor(ordered.length / 2)];
  return Math.floor((low + high) / 2);
}

function percentile(values, percent) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) * percent / 100)];
}

function overall(values, players) {
  const total = values.reduce((sum, value) => sum + value, 0);
  return {
    rolls: values.length,
    total,
    mean: meanFloor(total, values.length),
    median: medianValue(values),
    high: values.length > 0 ? Math.max(...values) : 0,
    low: values.length > 0 ? Math.min(...values) : 0,
    players,
  };
}

function playerRows(records, players) {
  const buckets = Array.from({ length: players }, () => []);
  for (const record of records) {
    buckets[record.player - 1].push(record.total);
  }
  return buckets.map((values, index) => {
    const total = values.reduce((sum, value) => sum + value, 0);
    return {
      id: index + 1,
      rolls: values.length,
      total,
      mean: meanFloor(total, values.length),
    };
  });
}

function ranked(rows) {
  return rows.slice().sort((left, right) => {
    if (left.total !== right.total) {
      return right.total - left.total;
    }
    return left.id - right.id;
  }).map((row, index) => ({ id: row.id, score: row.total, rank: index + 1 }));
}

function renderStats(records, players) {
  const values = records.map((record) => record.total);
  const summary = overall(values, players);
  const lines = ["OK STATS rolls=" + summary.rolls + " total=" + summary.total +
    " mean=" + summary.mean + " median=" + summary.median +
    " high=" + summary.high + " low=" + summary.low];
  const rows = playerRows(records, players);
  for (const row of rows) {
    lines.push("PLAYER id=" + row.id + " rolls=" + row.rolls +
      " total=" + row.total + " mean=" + row.mean);
  }
  for (const row of ranked(rows)) {
    lines.push("RANK id=" + row.id + " score=" + row.score + " rank=" + row.rank);
  }
  return lines;
}

module.exports = { meanFloor, medianValue, overall, percentile, playerRows, ranked, renderStats };
