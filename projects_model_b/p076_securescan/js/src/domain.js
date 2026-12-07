"use strict";

const CATEGORY_WEIGHTS = {
  malware: 4,
  ransomware: 5,
  pup: 2,
  integrity: 3,
  suspicious: 2,
};
const CATEGORIES = Object.keys(CATEGORY_WEIGHTS);
const STATUSES = ["OPEN", "QUARANTINED", "IGNORED", "CLEARED"];
const AUTO_QUARANTINE = ["malware", "ransomware"];

function categoryWeight(category) {
  const weight = CATEGORY_WEIGHTS[category];
  return weight === undefined ? 0 : weight;
}

function threatIndex(risk, category) {
  return Math.floor((risk * categoryWeight(category) * 2) / 5);
}

function severity(risk) {
  if (risk >= 800) {
    return "CRITICAL";
  }
  if (risk >= 600) {
    return "HIGH";
  }
  if (risk >= 400) {
    return "MEDIUM";
  }
  if (risk >= 100) {
    return "LOW";
  }
  return "CLEAN";
}

function autoQuarantine(entity) {
  return AUTO_QUARANTINE.indexOf(entity.category) >= 0 && entity.risk >= 600;
}

function validCategory(category) {
  return Object.prototype.hasOwnProperty.call(CATEGORY_WEIGHTS, category);
}

function validStatus(status) {
  return STATUSES.indexOf(status) >= 0;
}

function createEntity(scanId, target, risk, category, sizeKb, status) {
  return {
    scanId,
    target,
    risk,
    category,
    sizeKb,
    status: status === undefined ? "OPEN" : status,
  };
}

function cloneEntity(entity) {
  return createEntity(entity.scanId, entity.target, entity.risk,
    entity.category, entity.sizeKb, entity.status);
}

module.exports = {
  CATEGORY_WEIGHTS,
  CATEGORIES,
  STATUSES,
  categoryWeight,
  threatIndex,
  severity,
  autoQuarantine,
  validCategory,
  validStatus,
  createEntity,
  cloneEntity,
};
