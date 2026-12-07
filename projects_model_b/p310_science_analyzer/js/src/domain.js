"use strict";

const VALUE_MIN = -1000000;
const VALUE_MAX = 1000000;
const WEIGHT_MIN = 1;
const WEIGHT_MAX = 100;
const LIMIT_MAX = 1000;
const TOP_MAX = 1000;
const ORDER_CHOICES = ["value_asc", "value_desc", "score_asc", "score_desc", "id_asc"];
const METRIC_CHOICES = ["score", "value", "weight"];

function createSample(sampleId, group, value, weight) {
  if (!Number.isInteger(value) || value < VALUE_MIN || value > VALUE_MAX) {
    throw new Error("value range");
  }
  if (!Number.isInteger(weight) || weight < WEIGHT_MIN || weight > WEIGHT_MAX) {
    throw new Error("weight range");
  }
  return Object.freeze({ sampleId, group, value, weight, score: value * weight });
}

function validSample(sample) {
  return Boolean(sample) && typeof sample.sampleId === "string" &&
    sample.sampleId.length > 0 && sample.sampleId.length <= 32 &&
    typeof sample.group === "string" && sample.group.length > 0 &&
    sample.group.length <= 24 && Number.isInteger(sample.value) &&
    Number.isInteger(sample.weight) && sample.weight >= WEIGHT_MIN &&
    sample.weight <= WEIGHT_MAX;
}

function changedSample(sample, value, weight) {
  return createSample(sample.sampleId, sample.group, value, weight);
}

function metricValue(sample, metric) {
  if (metric === "score") return sample.score;
  if (metric === "value") return sample.value;
  if (metric === "weight") return sample.weight;
  throw new Error("metric");
}

module.exports = {
  VALUE_MIN, VALUE_MAX, WEIGHT_MIN, WEIGHT_MAX, LIMIT_MAX, TOP_MAX,
  ORDER_CHOICES, METRIC_CHOICES, createSample, validSample, changedSample, metricValue
};
