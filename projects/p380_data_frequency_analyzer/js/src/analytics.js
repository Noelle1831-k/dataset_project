const query = require("./query");

function scaledCents(num, den) {
  const negative = num < 0;
  const amount = Math.floor((Math.abs(num) * 100) / den);
  return negative ? -amount : amount;
}

function formatCents(cents) {
  const sign = cents < 0 ? "-" : "";
  const value = Math.abs(cents);
  const whole = Math.floor(value / 100);
  const part = (value % 100).toString().padStart(2, "0");
  return sign + whole.toString() + "." + part;
}

function computeStats(ds) {
  const values = ds.values.slice().sort((a, b) => a - b);
  const n = values.length;
  let total = 0;
  for (let i = 0; i < n; i += 1) {
    total += values[i];
  }
  const meanCents = scaledCents(total, n);
  let medianCents = 0;
  if (n % 2 === 1) {
    medianCents = values[Math.floor(n / 2)] * 100;
  } else {
    const pair = values[n / 2 - 1] + values[n / 2];
    medianCents = scaledCents(pair, 2);
  }
  const result = query.freqTable(ds, null, null);
  let mode = result.table[0][0];
  let modeCount = 0;
  for (let i = 0; i < result.table.length; i += 1) {
    const entry = result.table[i];
    if (entry[1] > modeCount) {
      mode = entry[0];
      modeCount = entry[1];
    }
  }
  return { n, distinct: result.table.length, min: values[0], max: values[n - 1], total, meanCents, medianCents, mode, modeCount };
}

function printStats(ds, name) {
  const stats = computeStats(ds);
  const line = "STATS " + name + " n=" + stats.n + " distinct=" + stats.distinct +
    " min=" + stats.min + " max=" + stats.max + " sum=" + stats.total +
    " mean=" + formatCents(stats.meanCents) + " median=" + formatCents(stats.medianCents) +
    " mode=" + stats.mode + " mode_count=" + stats.modeCount;
  console.log(line);
}

module.exports = { scaledCents, formatCents, computeStats, printStats };
