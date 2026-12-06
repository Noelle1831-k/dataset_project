"use strict";

function baseWeight(sev) {
  return (10 * sev * (1 + sev)) / 2;
}

function srcCounts(events) {
  const counts = {};
  for (const ev of events) {
    const cur = counts[ev.src];
    counts[ev.src] = cur === undefined ? 1 : cur + 1;
  }
  return counts;
}

function riskScore(ev, counts) {
  const weight = baseWeight(ev.sev);
  const noise = (100 - ev.conf) / 10.0;
  const rep = ev.count * 2;
  let score = weight + rep + noise;
  if ((counts[ev.src] || 0) >= 3) {
    score *= 1.05;
  }
  if (score > 200.0) {
    score = 200.0;
  }
  return score;
}

function levelOf(score) {
  if (score < 40) {
    return "LOW";
  } else if (score < 90) {
    return "MOD";
  } else if (score < 140) {
    return "HIGH";
  }
  return "CRIT";
}

function ranked(events, minSev) {
  const counts = srcCounts(events);
  const rows = [];
  for (const ev of events) {
    if (ev.sev < minSev) {
      continue;
    }
    rows.push({ score: riskScore(ev, counts), id: ev.eid });
  }
  rows.sort((a, b) => {
    if (a.score !== b.score) {
      return b.score - a.score;
    }
    if (a.id < b.id) {
      return -1;
    }
    return a.id > b.id ? 1 : 0;
  });
  return rows;
}

function aggregate(events) {
  if (events.length === 0) {
    return { n: 0, avg: 0.0, max: 0.0, min: 0.0, src: 0 };
  }
  const counts = srcCounts(events);
  let total = 0.0;
  let hi = 0.0;
  let lo = 1e18;
  for (const ev of events) {
    const s = riskScore(ev, counts);
    total += s;
    if (s > hi) {
      hi = s;
    }
    if (s < lo) {
      lo = s;
    }
  }
  const n = events.length;
  return { n: n, avg: total / n, max: hi, min: lo, src: Object.keys(counts).length };
}

function applyBatch(events, mode, src, k) {
  let changed = 0;
  for (const ev of events) {
    if (ev.src !== src) {
      continue;
    }
    let next = mode === "rise" ? ev.conf + k : ev.conf - k;
    if (next < 0) {
      next = 0;
    }
    if (next > 100) {
      next = 100;
    }
    if (next !== ev.conf) {
      ev.conf = next;
    } else {
      ev.bump();
      changed += 1;
      continue;
    }
    ev.bump();
    changed += 1;
  }
  return changed;
}

module.exports = { baseWeight, srcCounts, riskScore, levelOf, ranked, aggregate, applyBatch };
