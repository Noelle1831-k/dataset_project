// Integer race simulation and statistical report rollups.
const { TRACKS, effectiveStats } = require("./domain");

function simulate(racer, track, weather) {
  const [speedWeight, accelWeight, handlingWeight, lengthMeters] = TRACKS[track];
  const [speed, accel, handling] = effectiveStats(racer);
  let ability = speed * speedWeight + accel * accelWeight + handling * handlingWeight;
  if (weather === "RAIN") ability -= Math.max(0, 80 - handling) * 3;
  else if (weather === "FOG") ability -= Math.max(0, 75 - speed) * 2;
  ability = Math.max(1, ability);
  return Math.floor((lengthMeters * 1000) / ability);
}

function computeMean(values) {
  if (values.length === 0) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function computeMedian(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function computePercentile(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor(((ordered.length - 1) * percent) / 100);
  return ordered[index];
}

function countOutliers(values) {
  if (values.length === 0) return 0;
  const ceiling = computeMean(values) + 50;
  let count = 0;
  for (const value of values) if (value > ceiling) count += 1;
  return count;
}

function evaluateMetrics(registry, racerId) {
  const racer = registry.get(racerId);
  if (!racer) return ["ERR NOT_FOUND"];
  const [speed, accel, handling] = effectiveStats(racer);
  const profile = `PROFILE id=${racer.racerId} vehicle=${racer.vehicle} setup=${racer.setup} speed=${speed} accel=${accel} handling=${handling} points=${racer.points} races=${racer.races} best_ms=${racer.bestMs}`;
  const points = registry.all().map((entry) => entry.points);
  const field = `FIELD racers=${points.length} mean_points=${computeMean(points)} median_points=${computeMedian(points)} p90_points=${computePercentile(points, 90)} outliers=${countOutliers(points)}`;
  return [profile, field];
}

module.exports = {
  simulate, computeMean, computeMedian, computePercentile, countOutliers, evaluateMetrics,
};
