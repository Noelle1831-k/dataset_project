"use strict";

// Aggregate statistics over live notebook state, integer-only arithmetic.

const query = require("./query");

function meanRev(st) {
  const values = query.revisionValues(st);
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianRev(st) {
  const values = query.revisionValues(st);
  if (values.length === 0) {
    return 0;
  }
  const index = Math.floor((values.length - 1) / 2);
  return values[index];
}

function dominantTag(st) {
  const counts = query.tagCounts(st);
  const tags = Object.keys(counts).sort();
  let bestTag = "-";
  let bestCount = 0;
  for (const tag of tags) {
    const count = counts[tag];
    if (count > bestCount) {
      bestTag = tag;
      bestCount = count;
    }
  }
  return bestTag;
}

function totalRevs(st) {
  let total = 0;
  for (const nid of Object.keys(st.notes)) {
    total += st.notes[nid].rev;
  }
  return total;
}

function handleStats(st, argv) {
  if (argv.length !== 0) {
    return ["ERR ARG"];
  }
  const out = [];
  out.push(`STATS notes ${st.liveCount()}`);
  out.push(`STATS revs ${totalRevs(st)}`);
  out.push(`STATS meanrev ${meanRev(st)}`);
  out.push(`STATS medrev ${medianRev(st)}`);
  out.push(`STATS tag ${dominantTag(st)}`);
  out.push(`STATS devices ${Object.keys(st.devices).length}`);
  out.push(`STATS synced ${st.counters.synced || 0}`);
  out.push("STATS END");
  return out;
}

module.exports = { meanRev, medianRev, dominantTag, totalRevs, handleStats };
