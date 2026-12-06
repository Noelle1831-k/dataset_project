"use strict";

const { riskHundredths, srcCounts } = require("./analytics");

function compare(a, b) {
  if (a.score !== b.score) {
    return a.score > b.score ? -1 : 1;
  }
  if (a.eid < b.eid) {
    return -1;
  }
  if (a.eid > b.eid) {
    return 1;
  }
  return 0;
}

function rankRows(events, minSev) {
  const counts = srcCounts(events);
  const rows = [];
  for (const ev of events) {
    if (ev.sev < minSev) {
      continue;
    }
    rows.push({ score: riskHundredths(ev, counts), eid: ev.eid });
  }
  rows.sort(compare);
  return rows;
}

function topK(rows, limit) {
  if (limit <= 0 || limit >= rows.length) {
    return rows;
  }
  return rows.slice(0, limit);
}

module.exports = { rankRows, topK, compare };
