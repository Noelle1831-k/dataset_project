// Aggregate statistics with integer means, medians and attainment ratios.

const parser = require("./parser");

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const n = ordered.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function summarize(items) {
  const n = items.length;
  let assigned = 0;
  let sales = 0;
  let quota = 0;
  const values = [];
  for (const item of items) {
    if (item.rep !== null) {
      assigned += 1;
    }
    sales += item.sales;
    quota += item.quota;
    values.push(item.sales);
  }
  const bps = quota > 0 ? Math.floor((sales * 10000) / quota) : 0;
  const mean = n > 0 ? Math.floor(sales / n) : 0;
  const med = medianOf(values);
  return { n, assigned, sales, quota, bps, mean, med };
}

function cmdStats(storeObj, rest) {
  const tokens = parser.tokenize(rest);
  if (tokens.length > 1) {
    return ["ERR ARGS"];
  }
  let scope = "ALL";
  const selected = [];
  if (tokens.length === 0) {
    for (const item of storeObj.terrs.values()) {
      selected.push(item);
    }
  } else {
    scope = tokens[0];
    if (!parser.validRegion(scope)) {
      return ["ERR ARGS"];
    }
    for (const item of storeObj.terrs.values()) {
      if (item.region === scope) {
        selected.push(item);
      }
    }
  }
  if (selected.length === 0 && scope !== "ALL") {
    return ["ERR NOENT"];
  }
  const parts = summarize(selected);
  const labels = ["TERR", "ASSIGNED", "SALES", "QUOTA", "BPS", "MEAN", "MEDIAN"];
  const values = [parts.n, parts.assigned, parts.sales, parts.quota, parts.bps, parts.mean, parts.med];
  let line = "STATS " + scope;
  for (let i = 0; i < labels.length; i += 1) {
    line += " " + labels[i] + " " + values[i];
  }
  return [line];
}

module.exports = { medianOf, summarize, cmdStats };
