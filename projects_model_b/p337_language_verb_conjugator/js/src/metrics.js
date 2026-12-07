"use strict";

function evaluateMetrics(registry, journal) {
  function report() {
    const records = registry.recordsList();
    const scores = records.map((verb) => verb.score).sort((left, right) => left - right);
    const count = scores.length;
    let total = 0;
    for (const score of scores) total += score;
    const mean = count ? Math.floor(total / count) : 0;
    const median = count ? scores[Math.floor((count - 1) / 2)] : 0;
    const p90 = count ? scores[Math.floor(((count - 1) * 90) / 100)] : 0;
    let irregular = 0;
    let drills = 0;
    for (const verb of records) {
      if (verb.irregular === 1) irregular += 1;
      drills += verb.drills;
    }
    return [`OK REPORT count=${count} avg=${mean} median=${median} p90=${p90} irregular=${irregular} drills=${drills}`];
  }

  function snapshotLine() {
    return `JOURNAL depth=${journal.depth()} serial=${journal.getSerial()}`;
  }

  return { report, snapshotLine };
}

module.exports = { evaluateMetrics };
