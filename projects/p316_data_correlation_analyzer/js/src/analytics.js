"use strict";

const syntax = require("./parser.js");

function isqrt(number) {
  if (number <= 0) {
    return 0;
  }
  let current = number;
  let nxt = Math.floor((current + 1) / 2);
  while (nxt < current) {
    current = nxt;
    nxt = Math.floor((current + number / current) / 2);
  }
  return current;
}

function direction(rbp) {
  if (rbp > 0) {
    return "pos";
  }
  if (rbp < 0) {
    return "neg";
  }
  return "zero";
}

function strength(rbp) {
  const magnitude = Math.abs(rbp);
  if (magnitude >= 9000) {
    return "strong";
  }
  if (magnitude >= 7000) {
    return "moderate";
  }
  if (magnitude >= 4000) {
    return "weak";
  }
  return "none";
}

function correlation(first, second) {
  const table = second.valueMap();
  let n = 0;
  let sx = 0;
  let sy = 0;
  let sxy = 0;
  let sxx = 0;
  let syy = 0;
  for (let pos = 0; pos < first.samples.length; pos += 1) {
    const pair = first.samples[pos];
    if (!table.has(pair[0])) {
      continue;
    }
    const x = pair[1];
    const y = table.get(pair[0]);
    n += 1;
    sx += x;
    sy += y;
    sxy += x * y;
    sxx += x * x;
    syy += y * y;
  }
  if (n < 2) {
    return [0, n];
  }
  const varx = n * sxx - sx * sx;
  const vary = n * syy - sy * sy;
  if (varx <= 0 || vary <= 0) {
    return [0, n];
  }
  const cov = n * sxy - sx * sy;
  const scale = isqrt(varx) * isqrt(vary);
  if (scale === 0) {
    return [0, n];
  }
  const magnitude = Math.abs(cov) * 10000;
  let rounded = Math.floor((2 * magnitude + scale) / (2 * scale));
  if (rounded > 10000) {
    rounded = 10000;
  }
  if (cov < 0) {
    rounded = -rounded;
  }
  return [rounded, n];
}

function commandCorr(store, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  if (!syntax.isName(args[0]) || !syntax.isName(args[1])) {
    return ["ERR NAME"];
  }
  const first = store.lookup(args[0]);
  const second = store.lookup(args[1]);
  if (first === null || second === null) {
    return ["ERR NOENT"];
  }
  const result = correlation(first, second);
  if (result[1] < 3) {
    return ["ERR FEW"];
  }
  const line = "CORR " + first.name + " " + second.name + " " + result[0] + " " +
    result[1] + " " + direction(result[0]) + " " + strength(result[0]);
  return [line];
}

function commandStats(store) {
  const ordered = store.ordered();
  let pairs = 0;
  let best = null;
  let bestAbs = -1;
  for (let i = 0; i < ordered.length; i += 1) {
    for (let j = i + 1; j < ordered.length; j += 1) {
      const result = correlation(ordered[i], ordered[j]);
      pairs += result[1];
      if (result[1] < 3) {
        continue;
      }
      const score = Math.abs(result[0]);
      const tag = ordered[i].name + ":" + ordered[j].name;
      if (score > bestAbs || (score === bestAbs && best !== null && tag < best[0])) {
        bestAbs = score;
        best = [tag, result[0]];
      }
    }
  }
  const head = "STATS vars=" + store.variables.length + " samples=" +
    store.totalSamples() + " pairs=" + pairs;
  if (best === null) {
    return [head + " best=none"];
  }
  return [head + " best=" + best[0] + ":" + best[1]];
}

function commandMatrix(store) {
  const ordered = store.ordered();
  const lines = ["MATRIX " + ordered.length];
  for (let row = 0; row < ordered.length; row += 1) {
    const cells = [ordered[row].name];
    for (let col = 0; col < ordered.length; col += 1) {
      const result = correlation(ordered[row], ordered[col]);
      const diagonal = ordered[row].name === ordered[col].name && result[1] >= 3;
      cells.push(diagonal ? "10000" : String(result[0]));
    }
    lines.push("MAT " + cells.join(" "));
  }
  return lines;
}

module.exports = {
  isqrt,
  direction,
  strength,
  correlation,
  commandCorr,
  commandStats,
  commandMatrix,
};
