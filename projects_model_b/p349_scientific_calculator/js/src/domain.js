// Scientific constants, entity builders and deterministic integer math.
const MAX_VALUE = 1e12;
const SCALE = 1e6;
const BANDS = ["ZERO", "SMALL", "MEDIUM", "LARGE"];

function bandOf(value) {
  if (value === 0) return "ZERO";
  const magnitude = Math.abs(value);
  if (magnitude <= 100) return "SMALL";
  if (magnitude <= 10000) return "MEDIUM";
  return "LARGE";
}

function truncDiv(a, b) {
  if (b === 0) throw new Error("division by zero");
  const quotient = Math.floor(Math.abs(a) / Math.abs(b));
  return (a < 0) !== (b < 0) ? -quotient : quotient;
}

function truncMod(a, b) {
  return a - truncDiv(a, b) * b;
}

function isqrt(n) {
  if (n < 0) throw new Error("negative square root");
  let low = 0;
  let high = Math.min(n, 2000000);
  while (low <= high) {
    const mid = Math.floor((low + high) / 2);
    if (mid * mid <= n) low = mid + 1;
    else high = mid - 1;
  }
  return high;
}

function powInt(base, exponent) {
  if (!Number.isInteger(exponent) || exponent < 0 || exponent > 12) {
    throw new Error("bad exponent");
  }
  let result = 1;
  for (let step = 0; step < exponent; step += 1) {
    result *= base;
    if (Math.abs(result) > MAX_VALUE) throw new Error("overflow");
  }
  return result;
}

function log10Floor(n) {
  if (n <= 0) throw new Error("bad logarithm");
  let value = n;
  let count = 0;
  while (value >= 10) {
    value = Math.floor(value / 10);
    count += 1;
  }
  return count;
}

function exp2(n) {
  if (!Number.isInteger(n) || n < 0 || n > 30) throw new Error("bad exponent");
  return Math.pow(2, n);
}

function sinSeries(degrees) {
  const x = degrees * 17453;
  const x2 = Math.floor((x * x) / SCALE);
  let term = x;
  let total = x;
  let sign = -1;
  for (let k = 1; k < 7; k += 1) {
    const magnitude = Math.floor((Math.abs(term) * x2) / SCALE);
    term = Math.floor(magnitude / ((2 * k) * (2 * k + 1)));
    total += sign * term;
    sign = -sign;
  }
  return total;
}

function sinDeg(degrees) {
  let angle = degrees % 360;
  if (angle < 0) angle += 360;
  let value;
  let negative;
  if (angle <= 90) {
    value = sinSeries(angle); negative = false;
  } else if (angle <= 180) {
    value = sinSeries(180 - angle); negative = false;
  } else if (angle <= 270) {
    value = sinSeries(angle - 180); negative = true;
  } else {
    value = sinSeries(360 - angle); negative = true;
  }
  return negative ? -value : value;
}

function cosDeg(degrees) {
  return sinDeg(degrees + 90);
}

function buildCalculation(calcId, expr, value) {
  return { calcId, expr, value, band: bandOf(value) };
}

module.exports = { MAX_VALUE, SCALE, BANDS, bandOf, truncDiv, truncMod, isqrt,
  powInt, log10Floor, exp2, sinDeg, cosDeg, buildCalculation };
