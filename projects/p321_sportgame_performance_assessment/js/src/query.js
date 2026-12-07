"use strict";

const analytics = require("./analytics");

function athleteSummary(store, athlete) {
  let total = 0;
  let goals = 0;
  let count = 0;
  const records = store.athleteRecords(athlete.athId);
  for (let idx = 0; idx < records.length; idx += 1) {
    const rec = records[idx];
    total += analytics.scoreOf(rec.goals, rec.assists, rec.minutes, rec.shots);
    goals += rec.goals;
    count += 1;
  }
  return {
    ath_id: athlete.athId,
    name: athlete.name,
    total: total,
    goals: goals,
    records: count,
  };
}

function candidates(store, minTotal) {
  const rows = [];
  const roster = store.athletesOfSport(store.sport);
  for (let idx = 0; idx < roster.length; idx += 1) {
    const row = athleteSummary(store, roster[idx]);
    if (row.total >= minTotal) {
      rows.push(row);
    }
  }
  return rows;
}

function recordsOfSport(store) {
  const picked = [];
  for (let idx = 0; idx < store.order.length; idx += 1) {
    const rec = store.findRecord(store.order[idx]);
    if (rec === null) {
      continue;
    }
    const athlete = store.findAthlete(rec.athId);
    if (athlete === null) {
      continue;
    }
    if (athlete.sport === store.sport) {
      picked.push(rec);
    }
  }
  return picked;
}

function scanScores(store, floorValue) {
  const values = [];
  const records = recordsOfSport(store);
  let idx = 0;
  while (idx < records.length) {
    const rec = records[idx];
    const value = analytics.scoreOf(rec.goals, rec.assists, rec.minutes, rec.shots);
    if (value >= floorValue) {
      values.push(value);
    }
    idx += 1;
  }
  return values;
}

module.exports = { athleteSummary, candidates, recordsOfSport, scanScores };
