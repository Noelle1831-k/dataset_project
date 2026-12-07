"use strict";

function summarize(items) {
  const total = items.length;
  let totalSize = 0;
  let totalDur = 0;
  let oldest = 0;
  let newest = 0;
  const durs = [];
  for (let i = 0; i < items.length; i++) {
    const rec = items[i];
    totalSize += rec.size;
    totalDur += rec.dur;
    durs.push(rec.dur);
    if (oldest === 0 || rec.date < oldest) {
      oldest = rec.date;
    }
    if (rec.date > newest) {
      newest = rec.date;
    }
  }
  return { total: total, totalSize: totalSize, totalDur: totalDur, durs: durs, oldest: oldest, newest: newest };
}

function stats(store) {
  const agg = summarize(store.items);
  let mean = 0;
  let median = 0;
  if (agg.total > 0) {
    mean = Math.floor(agg.totalSize / agg.total);
    agg.durs.sort(function (left, right) {
      return left - right;
    });
    median = agg.durs[(agg.total - 1) >> 1];
  }
  return "OK STATS " + agg.total + " " + agg.totalSize + " " + agg.totalDur + " " +
    mean + " " + median + " " + store.kindCount("IMG") + " " +
    store.kindCount("VID") + " " + store.kindCount("AUD") + " " +
    agg.oldest + " " + agg.newest;
}

module.exports = { summarize, stats };
