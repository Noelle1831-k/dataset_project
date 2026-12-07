"use strict";

const domain = require("./domain");

function createRegistry() {
  const rows = new Map();

  function count() {
    return rows.size;
  }

  function has(oid) {
    return rows.has(oid);
  }

  function get(oid) {
    if (rows.has(oid)) {
      return rows.get(oid);
    }
    return null;
  }

  function insert(operative) {
    if (rows.has(operative.oid)) {
      return false;
    }
    rows.set(operative.oid, operative);
    return true;
  }

  function allIds() {
    return Array.from(rows.keys());
  }

  function allRows() {
    return Array.from(rows.values());
  }

  function statusCounts() {
    let ready = 0;
    let deployed = 0;
    let kia = 0;
    for (const row of allRows()) {
      if (row.status === domain.STATUS_READY) {
        ready += 1;
      } else if (row.status === domain.STATUS_DEPLOYED) {
        deployed += 1;
      } else {
        kia += 1;
      }
    }
    return [ready, deployed, kia];
  }

  function totals() {
    let shots = 0;
    let hits = 0;
    let score = 0;
    for (const row of allRows()) {
      shots += row.shots;
      hits += row.hits;
      score += row.score;
    }
    return [shots, hits, score];
  }

  function bestByScore() {
    let best = null;
    for (const row of allRows()) {
      if (best === null) {
        best = row;
      } else if (row.score > best.score) {
        best = row;
      } else if (row.score === best.score && row.oid < best.oid) {
        best = row;
      }
    }
    return best;
  }

  function sortedScores() {
    return allRows().map((row) => row.score);
  }

  return {
    count,
    has,
    get,
    insert,
    allIds,
    allRows,
    statusCounts,
    totals,
    bestByScore,
    sortedScores,
  };
}

module.exports = { createRegistry };
