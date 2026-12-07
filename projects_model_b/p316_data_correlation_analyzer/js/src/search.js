// Predicate scanning, Pearson coefficient and ranked pair search.
const lexer = require("./lexer");
const domain = require("./domain");

function isqrt(value) {
  if (value <= 0) {
    return 0;
  }
  if (value < 4) {
    return 1;
  }
  let guess = Math.floor(value / 2);
  for (;;) {
    const next = Math.floor((guess + Math.floor(value / guess)) / 2);
    if (next >= guess) {
      return guess;
    }
    guess = next;
  }
}

function truncDiv(numerator, denominator) {
  if (denominator === 0) {
    return 0;
  }
  const negative = numerator < 0 !== denominator < 0;
  const quotient = Math.floor(Math.abs(numerator) / Math.abs(denominator));
  return negative ? -quotient : quotient;
}

function pairedSeries(repo, left, right) {
  const series = [];
  for (const row of repo.rows()) {
    if (
      Object.prototype.hasOwnProperty.call(row.values, left) &&
      Object.prototype.hasOwnProperty.call(row.values, right)
    ) {
      series.push([row.values[left], row.values[right]]);
    }
  }
  return series;
}

function moments(series) {
  const n = series.length;
  let sx = 0;
  let sy = 0;
  let sxx = 0;
  let syy = 0;
  let sxy = 0;
  for (const [x, y] of series) {
    sx += x;
    sy += y;
    sxx += x * x;
    syy += y * y;
    sxy += x * y;
  }
  return { n, sx, sy, sxx, syy, sxy };
}

function correlate(repo, left, right) {
  if (left === right) {
    throw lexer.makeError("ARG", "same_var");
  }
  const names = repo.variables();
  if (names.indexOf(left) < 0) {
    throw lexer.makeError("NO_VAR", left);
  }
  if (names.indexOf(right) < 0) {
    throw lexer.makeError("NO_VAR", right);
  }
  const series = pairedSeries(repo, left, right);
  if (series.length < 2) {
    throw lexer.makeError("INSUFFICIENT", "pairs");
  }
  const sums = moments(series);
  const varX = sums.n * sums.sxx - sums.sx * sums.sx;
  const varY = sums.n * sums.syy - sums.sy * sums.sy;
  if (varX <= 0 || varY <= 0) {
    throw lexer.makeError("DEGENERATE", "variance");
  }
  const rootX = isqrt(varX);
  const rootY = isqrt(varY);
  if (rootX === 0 || rootY === 0) {
    throw lexer.makeError("DEGENERATE", "variance");
  }
  const numerator = sums.n * sums.sxy - sums.sx * sums.sy;
  const denominator = rootX * rootY;
  let magnitudeBp = Math.floor((Math.abs(numerator) * 10000) / denominator);
  if (magnitudeBp > 10000) {
    magnitudeBp = 10000;
  }
  const rBp = numerator < 0 ? -magnitudeBp : magnitudeBp;
  return {
    a: left,
    b: right,
    n: sums.n,
    rBp,
    klass: domain.classify(rBp),
  };
}

function rankPairs(repo, k) {
  const names = repo.variables();
  const scored = [];
  for (let i = 0; i < names.length; i += 1) {
    for (let j = i + 1; j < names.length; j += 1) {
      let entry = null;
      try {
        entry = correlate(repo, names[i], names[j]);
      } catch (err) {
        entry = null;
      }
      if (entry === null) {
        continue;
      }
      entry.mag = domain.magnitude(entry.rBp);
      scored.push(entry);
    }
  }
  scored.sort((left, right) => {
    if (left.mag !== right.mag) {
      return right.mag - left.mag;
    }
    if (left.rBp !== right.rBp) {
      return right.rBp - left.rBp;
    }
    if (left.a !== right.a) {
      return left.a < right.a ? -1 : 1;
    }
    if (left.b !== right.b) {
      return left.b < right.b ? -1 : 1;
    }
    return 0;
  });
  return scored.slice(0, k);
}

module.exports = { isqrt, truncDiv, pairedSeries, moments, correlate, rankPairs };
