"use strict";

const { STATUS, statusFor } = require("./domain");
const { topCategories } = require("./search");

function computeStats(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const count = ordered.length;
  if (count === 0) {
    return { count: 0, total: 0, mean: 0, median: 0, p90: 0, max: 0 };
  }
  let total = 0;
  for (let index = 0; index < count; index += 1) {
    total += ordered[index];
  }
  const mean = Math.floor(total / count);
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? ordered[middle]
    : Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
  const p90Index = Math.floor(((count - 1) * 90) / 100);
  return { count, total, mean, median, p90: ordered[p90Index], max: ordered[count - 1] };
}

function renderDocument(doc) {
  return `DOC id=${doc.docId} category=${doc.category} amount=${doc.amount} ` +
    `retention=${doc.retention} security=${doc.security} version=${doc.version}`;
}

function renderRow(doc) {
  return `ROW id=${doc.docId} category=${doc.category} amount=${doc.amount} ` +
    `retention=${doc.retention} security=${doc.security} version=${doc.version}`;
}

function renderReport(day, records, topK) {
  let active = 0;
  let due = 0;
  let expired = 0;
  const liveAmounts = [];
  records.forEach((doc) => {
    const state = statusFor(doc, day);
    if (state === STATUS.EXPIRED) {
      expired += 1;
    } else {
      liveAmounts.push(doc.amount);
      if (state === STATUS.DUE) {
        due += 1;
      } else {
        active += 1;
      }
    }
  });
  const lines = [`REPORT day=${day} total=${records.length} active=${active} due=${due} expired=${expired}`];
  topCategories(records, day, topK).forEach((entry, index) => {
    lines.push(`CATEGORY rank=${index + 1} name=${entry.name} count=${entry.count} amount=${entry.amount}`);
  });
  const stats = computeStats(liveAmounts);
  lines.push(`STAT count=${stats.count} total=${stats.total} mean=${stats.mean} ` +
    `median=${stats.median} p90=${stats.p90} max=${stats.max}`);
  return lines;
}

module.exports = { computeStats, renderDocument, renderRow, renderReport };
