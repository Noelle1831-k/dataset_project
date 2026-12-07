"use strict";
function medianValue(values) {
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) return values[middle];
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}
function evaluateMetrics(records) {
  if (records.length === 0) return null;
  const values = records.map((record) => record.severity).sort((a, b) => a - b);
  const count = values.length;
  let total = 0;
  for (const value of values) total += value;
  const median = medianValue(values);
  return { count, meanBp: Math.floor((total * 10000) / count), median,
    max: values[count - 1], min: values[0], spread: values[count - 1] - values[0] };
}
function renderReport(symptom, records) {
  const summary = evaluateMetrics(records);
  if (summary === null) return ["ERR EMPTY"];
  return [`OK REPORT symptom=${symptom} count=${summary.count} mean_bp=${summary.meanBp} median=${summary.median} max=${summary.max} min=${summary.min} spread=${summary.spread}`];
}
module.exports = { evaluateMetrics, renderReport };
