"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

function gather(store, project) {
  const pool = [];
  const ids = store.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const rec = store.get(ids[i]);
    if (project !== "*" && rec.project !== project) {
      continue;
    }
    pool.push(rec);
  }
  return pool;
}

function medianWeight(weights) {
  const total = weights.length;
  if (total === 0) {
    return 0;
  }
  const middle = Math.floor(total / 2);
  if (total % 2 === 1) {
    return weights[middle];
  }
  const low = weights[middle - 1];
  const high = weights[middle];
  return Math.floor((low + high) / 2);
}

function cmdStats(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const project = tokens[1];
  if (project !== "*" && !parser.validSlug(project, 32)) {
    return ["ERR PROJ"];
  }
  const pool = gather(store, project);
  let opened = 0;
  let resolved = 0;
  let sumw = 0;
  let maxw = 0;
  let tagged = 0;
  const weights = [];
  for (let i = 0; i < pool.length; i += 1) {
    const rec = pool[i];
    const weight = parser.severityWeight(rec.sev);
    sumw += weight;
    if (weight > maxw) {
      maxw = weight;
    }
    if (rec.tags.length > 0) {
      tagged += 1;
    }
    weights.push(weight);
    if (rec.status === "open") {
      opened += 1;
    } else {
      resolved += 1;
    }
  }
  const total = pool.length;
  let meanw = 0;
  if (total > 0) {
    meanw = Math.floor(sumw / total);
  }
  weights.sort(function (a, b) {
    return a - b;
  });
  const medianw = medianWeight(weights);
  let head = "STATS " + total + " " + opened + " " + resolved + " " + sumw + " ";
  head += meanw + " " + medianw + " " + maxw + " " + tagged;
  const lines = [head];
  const top = ranking.bestRecord(pool);
  if (top === null) {
    lines.push("TOP -1 0");
  } else {
    lines.push("TOP " + top.id + " " + ranking.recordScore(top));
  }
  const names = [];
  for (let i = 0; i < pool.length; i += 1) {
    if (!names.includes(pool[i].project)) {
      names.push(pool[i].project);
    }
  }
  names.sort();
  for (let i = 0; i < names.length; i += 1) {
    const name = names[i];
    let count = 0;
    let openCount = 0;
    for (let j = 0; j < pool.length; j += 1) {
      if (pool[j].project !== name) {
        continue;
      }
      count += 1;
      if (pool[j].status === "open") {
        openCount += 1;
      }
    }
    lines.push("P " + name + " " + count + " " + openCount);
  }
  return lines;
}

module.exports = { gather, medianWeight, cmdStats };
