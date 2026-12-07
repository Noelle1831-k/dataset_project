"use strict";

const MODALITIES = ["CT", "MR", "XR", "US"];
const REGIONS = ["HEAD", "CHEST", "ABDOMEN", "PELVIS", "SPINE"];
const LESION_TYPES = ["NODULE", "MASS", "CALC", "FRACTURE", "OPACITY"];
const MAX_LESIONS = 24;
const STATUS_REGISTERED = "REGISTERED";
const STATUS_ANALYZED = "ANALYZED";

function createStudy(ident, modality, region, quality) {
  return {
    ident,
    modality,
    region,
    quality,
    lesions: [],
    analyzed: false,
  };
}

function createLesion(kind, size, confidence) {
  return { kind, size, confidence };
}

function lesionPoints(lesion) {
  const capped = Math.min(lesion.size, 100);
  return Math.floor((lesion.confidence * (100 + capped)) / 1000);
}

function studyScore(study) {
  let total = 0;
  for (const lesion of study.lesions) {
    total += lesionPoints(lesion);
  }
  return Math.min(total, 9999);
}

function gradeFor(score) {
  if (score === 0) return "NORMAL";
  if (score <= 250) return "LOW";
  if (score <= 750) return "MODERATE";
  if (score <= 1500) return "HIGH";
  return "CRITICAL";
}

function alertsFor(study) {
  const score = studyScore(study);
  const alerts = [];
  if (study.lesions.some((item) => item.confidence >= 9000 && item.size >= 20)) {
    alerts.push("PRIORITY");
  }
  if (score >= 1500) alerts.push("HIGH_BURDEN");
  if (gradeFor(score) === "CRITICAL") alerts.push("CRITICAL");
  if (study.quality < 50) alerts.push("LOW_QUALITY");
  return alerts.length > 0 ? alerts.join("|") : "NONE";
}

function statusOf(study) {
  return study.analyzed ? STATUS_ANALYZED : STATUS_REGISTERED;
}

module.exports = {
  MODALITIES,
  REGIONS,
  LESION_TYPES,
  MAX_LESIONS,
  createStudy,
  createLesion,
  lesionPoints,
  studyScore,
  gradeFor,
  alertsFor,
  statusOf,
};
