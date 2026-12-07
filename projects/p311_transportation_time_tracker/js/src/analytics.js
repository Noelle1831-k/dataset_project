const SPEED = { walk: 80, bike: 250, drive: 600, transit: 400 };
const DELAY_BP = { walk: 0, bike: 25, drive: 60, transit: 45 };
const WAIT_BASE = { walk: 0, bike: 0, drive: 1, transit: 5 };

function estimate(mode, dist, start, traffic) {
  const speed = SPEED[mode];
  const base = Math.floor((dist + speed - 1) / speed);
  const delaybp = traffic * DELAY_BP[mode];
  const travel = Math.floor((base * (10000 + delaybp) + 9999) / 10000);
  let wait = WAIT_BASE[mode];
  if (mode === "transit") {
    wait = 5 + (start % 6);
  }
  return travel + wait;
}

function delayOf(rec) {
  if (rec.actual === null) {
    return null;
  }
  return rec.actual - rec.dur;
}

function collectStats(records) {
  const n = records.length;
  let total = 0;
  let onTime = 0;
  let delayed = 0;
  for (let i = 0; i < n; i += 1) {
    const rec = records[i];
    total += rec.dur;
    const delta = delayOf(rec);
    if (delta === null) {
      continue;
    }
    if (delta <= 5) {
      onTime += 1;
    } else {
      delayed += 1;
    }
  }
  if (n === 0) {
    return [0, 0, 0, 0, 0, 0, 0];
  }
  const durs = records.map((rec) => rec.dur).sort((x, y) => x - y);
  const mean = Math.floor(total / n);
  const median = durs[Math.floor((n - 1) / 2)];
  return [n, total, mean, median, durs[n - 1], onTime, delayed];
}

function formatStats(records) {
  const parts = collectStats(records);
  return "STATS " + parts.join(" ");
}

module.exports = { estimate, delayOf, collectStats, formatStats };
