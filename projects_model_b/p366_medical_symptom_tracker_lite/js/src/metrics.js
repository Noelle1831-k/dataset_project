/* Integer statistical rollups and report formatting. */

const { ProtocolError, decodeName, requireKeys } = require("./lexer");

function percentile90(values) {
  if (values.length === 0) {
    throw new Error("empty");
  }
  let index = Math.floor((90 * values.length + 99) / 100) - 1;
  if (index < 0) {
    index = 0;
  }
  return values[index];
}

function medianValue(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const count = ordered.length;
  if (count % 2 === 1) {
    return ordered[Math.floor(count / 2)];
  }
  return Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
}

function computeRollup(entries) {
  if (entries.length === 0) {
    return null;
  }
  let totalSev = 0;
  let maxSev = 0;
  let totalDur = 0;
  const durations = [];
  for (const entry of entries) {
    totalSev += entry.severity;
    totalDur += entry.duration;
    durations.push(entry.duration);
    if (entry.severity > maxSev) {
      maxSev = entry.severity;
    }
  }
  const count = entries.length;
  return {
    count,
    avg_sev_bp: Math.floor(totalSev * 1000 / count),
    max_sev: maxSev,
    total_dur: totalDur,
    med_dur: medianValue(durations),
    p90_dur: percentile90(durations.slice().sort((left, right) => left - right)),
  };
}

function parseReport(fields) {
  requireKeys(fields, [], ["patient", "symptom"]);
  const hasPatient = "patient" in fields;
  const hasSymptom = "symptom" in fields;
  if (hasPatient === hasSymptom) {
    throw new ProtocolError("SYNTAX");
  }
  if (hasPatient) {
    return { key: "patient", value: decodeName(fields.patient) };
  }
  return { key: "symptom", value: decodeName(fields.symptom) };
}

function renderReport(key, value, stats) {
  if (stats === null) {
    return "ERR EMPTY";
  }
  return `REPORT ${key}=${value} count=${stats.count} avg_sev_bp=${stats.avg_sev_bp} `
    + `max_sev=${stats.max_sev} total_dur=${stats.total_dur} `
    + `med_dur=${stats.med_dur} p90_dur=${stats.p90_dur}`;
}

function severityBand(avgBp) {
  if (avgBp >= 8000) return "critical";
  if (avgBp >= 6000) return "elevated";
  if (avgBp >= 4000) return "moderate";
  return "low";
}

function clampSeverity(value) {
  if (value < 1) return 1;
  if (value > 10) return 10;
  return value;
}

module.exports = {
  percentile90,
  medianValue,
  computeRollup,
  parseReport,
  renderReport,
  severityBand,
  clampSeverity,
};
