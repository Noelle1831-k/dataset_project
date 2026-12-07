"use strict";

function lowerMedian(values) {
  return values[Math.floor((values.length - 1) / 2)];
}

function scoreStats(store) {
  const scores = store.all().filter((row) => row.score >= 0).map((row) => row.score);
  scores.sort((a, b) => a - b);
  if (!scores.length) {
    return ["SCORE min=- max=- mean=- median=- q1=- q3=-"];
  }
  let total = 0;
  for (const value of scores) {
    total += value;
  }
  const mean = Math.floor(total / scores.length);
  const median = lowerMedian(scores);
  const half = Math.floor(scores.length / 2);
  let q1;
  let q3;
  if (half === 0) {
    q1 = scores[0];
    q3 = scores[0];
  } else {
    q1 = lowerMedian(scores.slice(0, half));
    q3 = lowerMedian(scores.slice(scores.length - half));
  }
  const iqr = q3 - q1;
  const low2 = 2 * q1 - 3 * iqr;
  const high2 = 2 * q3 + 3 * iqr;
  const line = "SCORE min=" + scores[0] + " max=" + scores[scores.length - 1] +
    " mean=" + mean + " median=" + median + " q1=" + q1 + " q3=" + q3;
  const outliers = [];
  for (const row of store.all()) {
    if (row.score < 0) {
      continue;
    }
    const twice = 2 * row.score;
    if (twice < low2 || twice > high2) {
      outliers.push(String(row.id));
    }
  }
  const ids = outliers.length ? outliers.join(",") : "-";
  return [line, "OUTLIERS count=" + outliers.length + " ids=" + ids];
}

function cityStats(store) {
  const counts = new Map();
  for (const row of store.all()) {
    if (row.city !== "_") {
      counts.set(row.city, (counts.get(row.city) || 0) + 1);
    }
  }
  if (!counts.size) {
    return "CITIES unique=0 top=-:0";
  }
  const ordered = Array.from(counts.entries());
  ordered.sort((a, b) => {
    if (a[1] !== b[1]) {
      return b[1] - a[1];
    }
    return a[0] < b[0] ? -1 : a[0] > b[0] ? 1 : 0;
  });
  return "CITIES unique=" + counts.size + " top=" + ordered[0][0] + ":" + ordered[0][1];
}

function profileReport(store) {
  let missingName = 0;
  let missingScore = 0;
  let missingCity = 0;
  for (const row of store.all()) {
    if (row.name === "_") {
      missingName += 1;
    }
    if (row.score < 0) {
      missingScore += 1;
    }
    if (row.city === "_") {
      missingCity += 1;
    }
  }
  const lines = ["COUNT " + String(store.count())];
  lines.push("MISSING name=" + missingName + " score=" + missingScore + " city=" + missingCity);
  for (const line of scoreStats(store)) {
    lines.push(line);
  }
  lines.push(cityStats(store));
  return lines;
}

module.exports = { lowerMedian, scoreStats, cityStats, profileReport };
