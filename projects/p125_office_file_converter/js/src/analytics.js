"use strict";

const parser = require("./parser");
const query = require("./query");

function meanOf(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort(function (a, b) {
    return a - b;
  });
  const length = ordered.length;
  const mid = Math.floor(length / 2);
  if (length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function cmdStats(store, args) {
  if (args.length !== 0) {
    throw new parser.Err("SYNTAX");
  }
  const total = store.size();
  const pending = query.countWhere(store, "status", "PENDING");
  const done = total - pending;
  const bytesTotal = store.totalBytes();
  const doneJobs = store.done();
  let costTotal = 0;
  let qualityTotal = 0;
  const qualities = [];
  for (let index = 0; index < doneJobs.length; index += 1) {
    const job = doneJobs[index];
    costTotal += job.cost;
    qualityTotal += job.quality;
    qualities.push(job.quality);
  }
  const costMean = meanOf(costTotal, done);
  let outliers = 0;
  for (let index = 0; index < doneJobs.length; index += 1) {
    if (doneJobs[index].cost > costMean * 2) {
      outliers += 1;
    }
  }
  return [
    "STATS jobs=" + total + " pending=" + pending + " done=" + done,
    "BYTES total=" + bytesTotal + " mean=" + meanOf(bytesTotal, total),
    "COST total=" + costTotal + " mean=" + costMean,
    "QUALITY mean=" + meanOf(qualityTotal, done) + " median=" + medianOf(qualities),
    "OUTLIERS " + outliers
  ];
}

module.exports = { meanOf, medianOf, cmdStats };
