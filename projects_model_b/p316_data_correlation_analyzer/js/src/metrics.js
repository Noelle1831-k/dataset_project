// Statistical rollups and canonical single-line rendering helpers.
const search = require("./search");

function describe(values) {
  const count = values.length;
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const meanMu = search.truncDiv(total * 1000, count);
  let medianMu = 0;
  if (count % 2 === 1) {
    medianMu = ordered[(count - 1) / 2] * 1000;
  } else {
    const low = ordered[count / 2 - 1];
    const high = ordered[count / 2];
    medianMu = search.truncDiv((low + high) * 1000, 2);
  }
  const lowest = ordered[0];
  const highest = ordered[count - 1];
  return {
    n: count,
    meanMu,
    medianMu,
    min: lowest,
    max: highest,
    spread: highest - lowest,
  };
}

function formatCorrelate(entry) {
  return (
    "OK CORRELATE a=" +
    entry.a +
    " b=" +
    entry.b +
    " n=" +
    entry.n +
    " r_bp=" +
    entry.rBp +
    " dir=" +
    entry.dir +
    " class=" +
    entry.klass
  );
}

function formatReport(varName, stats) {
  return (
    "OK REPORT var=" +
    varName +
    " n=" +
    stats.n +
    " mean_mu=" +
    stats.meanMu +
    " median_mu=" +
    stats.medianMu +
    " min=" +
    stats.min +
    " max=" +
    stats.max +
    " spread=" +
    stats.spread
  );
}

function formatPair(position, entry) {
  return (
    "PAIR rank=" +
    position +
    " a=" +
    entry.a +
    " b=" +
    entry.b +
    " r_bp=" +
    entry.rBp +
    " n=" +
    entry.n +
    " class=" +
    entry.klass
  );
}

function formatError(code) {
  return "ERR " + code;
}

module.exports = {
  describe,
  formatCorrelate,
  formatReport,
  formatPair,
  formatError,
};
