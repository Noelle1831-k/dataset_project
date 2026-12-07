"use strict";

function severityMedianX100(values) {
  const ordered = values.slice();
  ordered.sort((left, right) => left - right);
  const count = ordered.length;
  if (count === 0) {
    return 0;
  }
  if (count % 2 === 1) {
    return ordered[Math.floor(count / 2)] * 100;
  }
  const left = ordered[count / 2 - 1];
  const right = ordered[count / 2];
  return (left + right) * 50;
}

function computeStats(store, sym) {
  const rows = store.matching(sym);
  if (rows.length === 0) {
    return "STATS " + sym + " count=0";
  }
  rows.sort((left, right) => {
    if (left.day !== right.day) {
      return left.day - right.day;
    }
    return left.id - right.id;
  });
  const count = rows.length;
  let totalSev = 0;
  let totalDur = 0;
  let mild = 0;
  let moderate = 0;
  let severe = 0;
  for (let index = 0; index < rows.length; index += 1) {
    const rec = rows[index];
    totalSev += rec.severity;
    totalDur += rec.duration;
    if (rec.severity <= 3) {
      mild += 1;
    } else if (rec.severity <= 6) {
      moderate += 1;
    } else {
      severe += 1;
    }
  }
  const meanX100 = Math.floor((totalSev * 100) / count);
  const medianX100 = severityMedianX100(rows.map((rec) => rec.severity));
  const meanDur = Math.floor(totalDur / count);
  let minSev = rows[0].severity;
  let maxSev = rows[0].severity;
  let peak = rows[0];
  let above7 = 0;
  for (let index = 0; index < rows.length; index += 1) {
    const rec = rows[index];
    if (rec.severity < minSev) {
      minSev = rec.severity;
    }
    if (rec.severity > maxSev) {
      maxSev = rec.severity;
      peak = rec;
    }
    if (rec.severity >= 7) {
      above7 += 1;
    }
  }
  const first = rows[0];
  const last = rows[count - 1];
  const delta = last.severity - first.severity;
  const span = last.day - first.day;
  return (
    "STATS " + sym + " count=" + count +
    " mean_x100=" + meanX100 +
    " median_x100=" + medianX100 +
    " min=" + minSev +
    " max=" + maxSev +
    " total_dur=" + totalDur +
    " mean_dur=" + meanDur +
    " first=" + first.day +
    " last=" + last.day +
    " delta=" + delta +
    " above7=" + above7 +
    " mild=" + mild +
    " moderate=" + moderate +
    " severe=" + severe +
    " peak=" + peak.day +
    " span=" + span
  );
}

module.exports = { severityMedianX100, computeStats };
