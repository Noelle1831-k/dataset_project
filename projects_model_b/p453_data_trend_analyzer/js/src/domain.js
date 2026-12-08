// Series entity builders and invariant-preserving point helpers.

function createSeries(ident, label) {
  return { ident, label, points: [] };
}

function latestPeriod(series) {
  if (!series || series.points.length === 0) return 0;
  return series.points[series.points.length - 1][0];
}

function findIndex(series, period) {
  for (let index = 0; index < series.points.length; index += 1) {
    if (series.points[index][0] === period) return index;
  }
  return -1;
}

function canAppend(series, period) {
  return series.points.length === 0 || period > latestPeriod(series);
}

function appendPoint(series, period, value) {
  if (!canAppend(series, period)) return "ERR ORDER";
  series.points.push([period, value]);
  return "OK";
}

function removePoint(series, period) {
  const index = findIndex(series, period);
  if (index < 0) return "ERR NOTFOUND";
  series.points.splice(index, 1);
  return "OK";
}

function pointCount(series) {
  return series.points.length;
}

function valuesOf(series) {
  const result = [];
  for (const point of series.points) result.push(point[1]);
  return result;
}

function windowPoints(series, window) {
  if (window <= 0 || window >= series.points.length) return series.points.slice();
  return series.points.slice(series.points.length - window);
}

module.exports = {
  createSeries,
  latestPeriod,
  findIndex,
  canAppend,
  appendPoint,
  removePoint,
  pointCount,
  valuesOf,
  windowPoints,
};
