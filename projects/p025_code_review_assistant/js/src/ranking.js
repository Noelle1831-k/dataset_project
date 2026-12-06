"use strict";

const { fmt2 } = require("./algo");

function rankEntries(entries) {
  const list = Array.from(entries.values());
  list.sort((a, b) => {
    if (a.report.millis !== b.report.millis) {
      return b.report.millis - a.report.millis;
    }
    return a.id - b.id;
  });
  return list;
}

function rankingLimit(total, wanted) {
  if (wanted < total) {
    return wanted;
  }
  return total;
}

function rankLines(entries, wanted) {
  const ranked = rankEntries(entries);
  const k = rankingLimit(ranked.length, wanted);
  const out = [`TOP ${k}`];
  for (let i = 0; i < k; i += 1) {
    const ent = ranked[i];
    out.push(`  #${i + 1} id=${ent.id} score=${fmt2(ent.report.millis)} grade=${ent.report.grade} rev=${ent.rev}`);
  }
  return out;
}

module.exports = { rankEntries, rankingLimit, rankLines };
