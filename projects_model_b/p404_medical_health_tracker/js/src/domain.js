"use strict";

const METRIC_ORDER = ["steps", "sleep", "nutrition", "stress", "exercise"];
const METRIC_RANGES = {
  steps: [0, 50000],
  sleep: [0, 1440],
  nutrition: [0, 10000],
  stress: [0, 100],
  exercise: [0, 1440],
};
const SEX_VALUES = ["M", "F", "X"];
const MAX_USERS = 100;
const MAX_RECORDS = 256;
const ERR = {
  syntax: "ERR SYNTAX",
  arg: "ERR ARG",
  range: "ERR RANGE",
  notFound: "ERR NOT_FOUND",
  exists: "ERR EXISTS",
  noRecord: "ERR NO_RECORD",
  full: "ERR FULL",
};

function metricBounds(metric) {
  return Object.prototype.hasOwnProperty.call(METRIC_RANGES, metric)
    ? METRIC_RANGES[metric]
    : null;
}

function checkMetric(metric, value) {
  const bounds = metricBounds(metric);
  if (bounds === null) {
    return ERR.arg;
  }
  return value < bounds[0] || value > bounds[1] ? ERR.range : null;
}

function createUser(uid, name, age, sex) {
  return { uid, name, age, sex, records: [], nextSeq: 1 };
}

function addRecord(user, metric, value) {
  if (user.records.length >= MAX_RECORDS) {
    return ERR.full;
  }
  user.records.push({ metric, value, seq: user.nextSeq });
  user.nextSeq += 1;
  return null;
}

function latestRecord(user, metric) {
  for (let index = user.records.length - 1; index >= 0; index -= 1) {
    if (user.records[index].metric === metric) {
      return user.records[index];
    }
  }
  return undefined;
}

function cloneUser(user) {
  return {
    uid: user.uid,
    name: user.name,
    age: user.age,
    sex: user.sex,
    records: user.records.map((record) => ({
      metric: record.metric,
      value: record.value,
      seq: record.seq,
    })),
    nextSeq: user.nextSeq,
  };
}

module.exports = {
  METRIC_ORDER,
  METRIC_RANGES,
  SEX_VALUES,
  MAX_USERS,
  MAX_RECORDS,
  ERR,
  metricBounds,
  checkMetric,
  createUser,
  addRecord,
  latestRecord,
  cloneUser,
};
