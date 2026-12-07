"use strict";

const MAX_SYMPTOMS = 64;
const HIGH = "HIGH";
const MODERATE = "MODERATE";
const LOW = "LOW";

function bandFor(severity) {
  if (severity >= 7) {
    return HIGH;
  }
  if (severity >= 4) {
    return MODERATE;
  }
  return LOW;
}

function cloneCondition(condition) {
  return {
    id: condition.id,
    name: condition.name,
    severity: condition.severity,
    duration: condition.duration,
    updates: condition.updates,
    symptoms: condition.symptoms.map((item) => ({
      name: item.name,
      severity: item.severity,
      minutes: item.minutes,
    })),
  };
}

function buildCondition(id, name, severity, duration) {
  if (!id || !name || severity < 1 || severity > 10 || duration < 0 || duration > 3650) {
    return null;
  }
  return { id, name, severity, duration, updates: 0, symptoms: [] };
}

function addSymptom(condition, name, severity, minutes) {
  if (condition.symptoms.length >= MAX_SYMPTOMS) {
    return false;
  }
  condition.symptoms.push({ name, severity, minutes });
  return true;
}

function symptomSeveritySum(condition) {
  return condition.symptoms.reduce((total, item) => total + item.severity, 0);
}

function symptomMinutesSum(condition) {
  return condition.symptoms.reduce((total, item) => total + item.minutes, 0);
}

function avgSymptomX100(condition) {
  const count = condition.symptoms.length;
  return count === 0 ? 0 : Math.floor(symptomSeveritySum(condition) * 100 / count);
}

function burden(condition) {
  return condition.severity * 100 + condition.duration * 2 +
    condition.symptoms.length * 25 + symptomSeveritySum(condition) * 10 +
    Math.floor(symptomMinutesSum(condition) / 10);
}

module.exports = {
  MAX_SYMPTOMS,
  HIGH,
  MODERATE,
  LOW,
  bandFor,
  cloneCondition,
  buildCondition,
  addSymptom,
  symptomSeveritySum,
  symptomMinutesSum,
  avgSymptomX100,
  burden,
};
