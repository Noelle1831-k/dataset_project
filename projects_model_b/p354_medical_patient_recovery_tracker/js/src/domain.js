"use strict";

const { makeError } = require("./lexer");

const STATUS_ACTIVE = "active";
const STATUS_HOLD = "on_hold";
const STATUS_DISCHARGED = "discharged";
const STATUSES = [STATUS_ACTIVE, STATUS_HOLD, STATUS_DISCHARGED];

const KIND_MED = "med";
const KIND_PT = "pt";
const KIND_APPT = "appt";
const KINDS = [KIND_MED, KIND_PT, KIND_APPT];
const KIND_WEIGHT = { med: 100, pt: 120, appt: 105 };

const PLANS = ["basic", "plus", "intensive"];
const PLAN_TARGET = { basic: 12000, plus: 20000, intensive: 32000 };

const BASELINE_MIN = 0;
const BASELINE_MAX = 800;
const POINTS_MAX = 200;
const SCORE_CAP = 1000;
const BPS_CAP = 10000;
const NAME_MAX = 24;

function createPatient(pid, name, plan, baseline) {
  return {
    pid,
    name,
    plan,
    baseline,
    status: STATUS_ACTIVE,
    milestones: [],
  };
}

function clonePatient(patient) {
  const copy = createPatient(patient.pid, patient.name, patient.plan, patient.baseline);
  copy.status = patient.status;
  copy.milestones = patient.milestones.map((item) => ({
    seq: item.seq,
    kind: item.kind,
    points: item.points,
  }));
  return copy;
}

function weightedTotal(patient) {
  return patient.milestones.reduce(
    (total, item) => total + item.points * KIND_WEIGHT[item.kind],
    0,
  );
}

function scoreOf(patient) {
  const value = patient.baseline + Math.floor(weightedTotal(patient) / 100);
  return value > SCORE_CAP ? SCORE_CAP : value;
}

function adherenceOf(patient) {
  const value = Math.floor((weightedTotal(patient) * BPS_CAP) / PLAN_TARGET[patient.plan]);
  return value > BPS_CAP ? BPS_CAP : value;
}

function lastKind(patient) {
  return patient.milestones.length ? patient.milestones[patient.milestones.length - 1].kind : "none";
}

function trendOf(patient) {
  const count = patient.milestones.length;
  if (count === 0) return "none";
  if (count === 1) return patient.milestones[0].points > 0 ? "rising" : "flat";
  const last = patient.milestones[count - 1].points;
  const prior = patient.milestones[count - 2].points;
  if (last > prior) return "rising";
  return last === prior ? "flat" : "falling";
}

function validName(text) {
  return typeof text === "string" && text.length > 0
    && text.length <= NAME_MAX && /^[A-Za-z0-9_-]+$/.test(text);
}

function buildPatient(pid, name, plan, baseline) {
  if (!validName(pid) || pid.length > 16) throw makeError("ARG");
  if (!validName(name)) throw makeError("ARG");
  if (!PLANS.includes(plan)) throw makeError("ARG");
  if (baseline < BASELINE_MIN || baseline > BASELINE_MAX) throw makeError("RANGE");
  return createPatient(pid, name, plan, baseline);
}

function appendMilestone(patient, kind, points) {
  if (patient.status === STATUS_DISCHARGED) throw makeError("LOCKED");
  if (!KINDS.includes(kind) || points < 0 || points > POINTS_MAX) throw makeError("ARG");
  const item = { seq: patient.milestones.length + 1, kind, points };
  patient.milestones.push(item);
  return item;
}

function applyStatus(patient, status) {
  if (patient.status === STATUS_DISCHARGED) throw makeError("LOCKED");
  if (!STATUSES.includes(status)) throw makeError("ARG");
  if (status === patient.status) throw makeError("ARG");
  patient.status = status;
  return patient;
}

module.exports = {
  STATUS_ACTIVE,
  STATUSES,
  KINDS,
  PLANS,
  BASELINE_MIN,
  BASELINE_MAX,
  POINTS_MAX,
  SCORE_CAP,
  createPatient,
  clonePatient,
  weightedTotal,
  scoreOf,
  adherenceOf,
  lastKind,
  trendOf,
  buildPatient,
  appendMilestone,
  applyStatus,
};
