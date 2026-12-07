"use strict";

const { STAGES } = require("./domain");
const { cmpText } = require("./lexer");

function timeKey(a, b) {
  // Fastest first, then insertion sequence, then vehicle id.
  if (a.time !== b.time) {
    return a.time - b.time;
  }
  if (a.seq !== b.seq) {
    return a.seq - b.seq;
  }
  return cmpText(a.vid, b.vid);
}

function leaderboard(results, stage, topK) {
  const pool = results.filter((record) => record.stage === stage);
  pool.sort(timeKey);
  return pool.slice(0, topK);
}

function filterResults(results, vehicles, cls, maxTime) {
  // Range scan honouring an optional class predicate.
  const hits = [];
  for (const record of results) {
    if (record.time > maxTime) {
      continue;
    }
    if (cls !== "all") {
      const vehicle = vehicles.get(record.vid);
      if (vehicle === undefined || vehicle.cls !== cls) {
        continue;
      }
    }
    hits.push(record);
  }
  hits.sort((a, b) => {
    if (a.time !== b.time) {
      return a.time - b.time;
    }
    const byVid = cmpText(a.vid, b.vid);
    if (byVid !== 0) {
      return byVid;
    }
    const byStage = cmpText(a.stage, b.stage);
    if (byStage !== 0) {
      return byStage;
    }
    return a.seq - b.seq;
  });
  return hits;
}

function bestByStage(results) {
  const winners = [];
  for (const stage of STAGES) {
    const pool = results.filter((record) => record.stage === stage);
    if (pool.length === 0) {
      continue;
    }
    pool.sort(timeKey);
    winners.push(pool[0]);
  }
  return winners;
}

function scanRig(results, vid) {
  const pool = results.filter((record) => record.vid === vid);
  pool.sort(timeKey);
  return pool;
}

module.exports = { timeKey, leaderboard, filterResults, bestByStage, scanRig };
