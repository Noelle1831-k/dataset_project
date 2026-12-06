"use strict";

function computeStats(store) {
  const count = store.count();
  if (count === 0) {
    return { count: 0, total: 0, avg: 0, median: 0, cultures: 0, top: "none" };
  }
  let total = 0;
  let ratingTotal = 0;
  const cultures = new Set();
  const formCounts = {};
  const ratings = [];
  for (let pos = 0; pos < store.records.length; pos += 1) {
    const record = store.records[pos];
    total += record.duration;
    ratingTotal += record.rating;
    cultures.add(record.culture);
    ratings.push(record.rating);
    if (formCounts[record.form] === undefined) {
      formCounts[record.form] = 1;
    } else {
      formCounts[record.form] += 1;
    }
  }
  ratings.sort((left, right) => left - right);
  const avg = Math.floor(ratingTotal / count);
  const median = ratings[Math.floor((count - 1) / 2)];
  const candidates = Object.keys(formCounts);
  candidates.sort((left, right) => {
    if (formCounts[left] !== formCounts[right]) {
      return formCounts[right] - formCounts[left];
    }
    if (left < right) {
      return -1;
    }
    return left > right ? 1 : 0;
  });
  return {
    count,
    total,
    avg,
    median,
    cultures: cultures.size,
    top: candidates[0],
  };
}

function statsLine(store) {
  const stats = computeStats(store);
  if (stats.count === 0) {
    return "STATS count=0 total_duration=0 avg_rating=0 median_rating=0 cultures=0 top_form=none";
  }
  return (
    "STATS count=" + String(stats.count) +
    " total_duration=" + String(stats.total) +
    " avg_rating=" + String(stats.avg) +
    " median_rating=" + String(stats.median) +
    " cultures=" + String(stats.cultures) +
    " top_form=" + stats.top
  );
}

module.exports = { computeStats, statsLine };
