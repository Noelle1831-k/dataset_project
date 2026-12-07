"use strict";

const SPORTS = ["SPRINT", "JUMP", "LIFT", "SWIM", "SERVE", "DUNK"];
const JOINT_TARGETS = {
  KNEE: 90,
  ELBOW: 120,
  HIP: 45,
  ANKLE: 20,
  SHOULDER: 160,
  TORSO: 10,
};
const JOINTS = Object.keys(JOINT_TARGETS);
const ANGLE_MIN = 0;
const ANGLE_MAX = 180;
const TICK_MIN = 0;
const TICK_MAX = 1000000;
const SCORE_MAX = 10000;
const DEVIATION_SPAN = 180;
const OVEREXTEND_LIMIT = 45;
const LOW_SAMPLE_LIMIT = 3;
const GRADE_BANDS = [
  [9000, "ELITE"],
  [8000, "STRONG"],
  [6500, "SOLID"],
  [5000, "DEVELOPING"],
];

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function isSport(token) {
  return SPORTS.indexOf(token) >= 0;
}

function isJoint(token) {
  return Object.prototype.hasOwnProperty.call(JOINT_TARGETS, token);
}

function gradeFor(score) {
  for (let i = 0; i < GRADE_BANDS.length; i += 1) {
    if (score >= GRADE_BANDS[i][0]) {
      return GRADE_BANDS[i][1];
    }
  }
  return "NEEDS_WORK";
}

function sampleAccuracy(joint, angle) {
  // Deviation is always non-negative so floor division is portable.
  const deviation = Math.abs(angle - JOINT_TARGETS[joint]);
  const accuracy = SCORE_MAX - Math.floor((deviation * SCORE_MAX) / DEVIATION_SPAN);
  return { deviation, accuracy };
}

function buildAthlete(aid, sport) {
  if (!isSport(sport)) {
    throw new DomainError("SPORT");
  }
  return { aid, sport, lastTick: -1, samples: [] };
}

function appendSample(athlete, tick, joint, angle) {
  if (!isJoint(joint)) {
    throw new DomainError("JOINT");
  }
  if (tick <= athlete.lastTick) {
    throw new DomainError("TICK_ORDER");
  }
  const measured = sampleAccuracy(joint, angle);
  athlete.samples.push({
    tick,
    joint,
    angle,
    deviation: measured.deviation,
    accuracy: measured.accuracy,
  });
  athlete.lastTick = tick;
  return measured.accuracy;
}

function flagsFor(athlete) {
  const flags = [];
  if (athlete.samples.length < LOW_SAMPLE_LIMIT) {
    flags.push("LOW_SAMPLE");
  }
  for (let i = 0; i < athlete.samples.length; i += 1) {
    if (athlete.samples[i].deviation > OVEREXTEND_LIMIT) {
      flags.push("OVEREXTEND");
      break;
    }
  }
  return flags;
}

function flagsText(flags) {
  return flags.length > 0 ? flags.join(",") : "NONE";
}

module.exports = {
  SPORTS, JOINT_TARGETS, JOINTS, ANGLE_MIN, ANGLE_MAX, TICK_MIN, TICK_MAX,
  SCORE_MAX, DEVIATION_SPAN, OVEREXTEND_LIMIT, LOW_SAMPLE_LIMIT, GRADE_BANDS,
  DomainError, isSport, isJoint, gradeFor, sampleAccuracy, buildAthlete,
  appendSample, flagsFor, flagsText,
};
