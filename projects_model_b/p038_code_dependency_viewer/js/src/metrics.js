"use strict";

const { fail } = require("./lexer");

function meanX100(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor((total * 100) / values.length);
}

function medianX100(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle] * 100;
  }
  return (ordered[middle - 1] + ordered[middle]) * 50;
}

function formatX100(value) {
  if (value < 0) {
    fail("RANGE", "metric<0");
  }
  const fraction = (value % 100).toString().padStart(2, "0");
  return `${Math.floor(value / 100)}.${fraction}`;
}

function summaryLine(total, shown, values) {
  return `OK FILTER total=${total} shown=${shown} mean=${formatX100(meanX100(values))} median=${formatX100(medianX100(values))}`;
}

module.exports = { meanX100, medianX100, formatX100, summaryLine };
