"use strict";

const store = require("./store");
const parser = require("./parser");

const LOW_THRESHOLD = 5000;

function collectBp(db, module) {
  const ids = store.moduleIds(db, module);
  const values = [];
  let total = 0;
  let covered = 0;
  for (let i = 0; i < ids.length; i += 1) {
    const rec = db.find(ids[i]);
    if (rec === null) {
      continue;
    }
    values.push(store.recordBp(rec));
    total += rec.total;
    covered += rec.covered;
  }
  values.sort((a, b) => a - b);
  return { values: values, total: total, covered: covered };
}

function handleStats(db, args) {
  if (!parser.expectArgs(args, 0, 1)) {
    return ["ERR SYNTAX"];
  }
  const module = store.parseModule(args, 0);
  if (module === null) {
    return ["ERR ARG"];
  }
  const data = collectBp(db, module);
  const values = data.values;
  const count = values.length;
  let meanBp = 0;
  let medianBp = 0;
  let minBp = 0;
  let maxBp = 0;
  let low = 0;
  if (count > 0) {
    let sum = 0;
    for (let i = 0; i < count; i += 1) {
      sum += values[i];
    }
    meanBp = Math.floor(sum / count);
    minBp = values[0];
    maxBp = values[count - 1];
    const middle = Math.floor(count / 2);
    if (count % 2 === 1) {
      medianBp = values[middle];
    } else {
      medianBp = Math.floor((values[middle - 1] + values[middle]) / 2);
    }
    for (let i = 0; i < count; i += 1) {
      if (values[i] < LOW_THRESHOLD) {
        low += 1;
      }
    }
  }
  let text = "STATS files=" + String(count) + " total=" + String(data.total);
  text += " covered=" + String(data.covered) + " mean_bp=" + String(meanBp);
  text += " median_bp=" + String(medianBp) + " min_bp=" + String(minBp);
  text += " max_bp=" + String(maxBp) + " low=" + String(low);
  return [text];
}

function handleHeat(db, args) {
  if (!parser.expectArgs(args, 0, 1)) {
    return ["ERR SYNTAX"];
  }
  const module = store.parseModule(args, 0);
  if (module === null) {
    return ["ERR ARG"];
  }
  const ids = store.moduleIds(db, module);
  const lines = ["HEAT " + String(ids.length)];
  for (let i = 0; i < ids.length; i += 1) {
    const rec = db.find(ids[i]);
    if (rec === null) {
      continue;
    }
    const bp = store.recordBp(rec);
    lines.push(rec.fileId + " " + store.bandFor(bp) + " " + String(bp));
  }
  return lines;
}

module.exports = { handleStats, handleHeat, collectBp, LOW_THRESHOLD };
