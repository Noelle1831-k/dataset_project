"use strict";

const ACUITY_MIN = 0;
const ACUITY_MAX = 100;
const WEIGHT_MIN = 1;
const WEIGHT_MAX = 1000;
const MAX_RECORDS = 256;
const JOURNAL_CAP = 64;

const BAND_CRITICAL = "CRITICAL";
const BAND_HIGH = "HIGH";
const BAND_MODERATE = "MODERATE";
const BAND_LOW = "LOW";

function createCondition(cid, name, acuity, weight, symptoms) {
  return {
    cid,
    name,
    acuity,
    weight,
    symptoms: symptoms.slice().sort(),
  };
}

function copyCondition(cond) {
  return createCondition(cond.cid, cond.name, cond.acuity, cond.weight, cond.symptoms);
}

function symptomCount(cond) {
  return cond.symptoms.length;
}

function hasSymptom(cond, symptom) {
  return cond.symptoms.indexOf(symptom) >= 0;
}

function riskIndex(acuity, weight) {
  return Math.floor((acuity * weight) / 10);
}

function riskBand(risk) {
  if (risk >= 7000) return BAND_CRITICAL;
  if (risk >= 4500) return BAND_HIGH;
  if (risk >= 2000) return BAND_MODERATE;
  return BAND_LOW;
}

function conditionRisk(cond) {
  return riskIndex(cond.acuity, cond.weight);
}

function conditionBand(cond) {
  return riskBand(conditionRisk(cond));
}

module.exports = {
  ACUITY_MIN, ACUITY_MAX, WEIGHT_MIN, WEIGHT_MAX,
  MAX_RECORDS, JOURNAL_CAP,
  BAND_CRITICAL, BAND_HIGH, BAND_MODERATE, BAND_LOW,
  createCondition, copyCondition, symptomCount, hasSymptom,
  riskIndex, riskBand, conditionRisk, conditionBand,
};
