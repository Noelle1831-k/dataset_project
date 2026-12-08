// Traffic segment entities, score arithmetic and status bands.
const FREE = "FREE";
const BUSY = "BUSY";
const HEAVY = "HEAVY";
const GRIDLOCK = "GRIDLOCK";
const STATUSES = Object.freeze([FREE, BUSY, HEAVY, GRIDLOCK]);
const STATUS_INDEX = Object.freeze({ FREE: 0, BUSY: 1, HEAVY: 2, GRIDLOCK: 3 });
const SCORE_MAX = 10000;

function validateObservation(speed, flow, occ) {
  if (speed < 0 || speed > 200 || flow < 0 || flow > 10000 ||
      occ < 0 || occ > 10000) {
    throw new RangeError("observation");
  }
}

function speedGapBp(speed) {
  const gap = Math.max(0, 100 - speed);
  return Math.min(SCORE_MAX, gap * 100);
}

function flowPressureBp(flow) {
  return Math.min(SCORE_MAX, flow * 2);
}

function scoreFor(speed, flow, occ) {
  const raw = Math.floor((occ * 6 + speedGapBp(speed) * 3 +
    flowPressureBp(flow)) / 10);
  return Math.min(SCORE_MAX, raw);
}

function classify(score) {
  if (score < 2500) {
    return FREE;
  }
  if (score < 5000) {
    return BUSY;
  }
  if (score < 7500) {
    return HEAVY;
  }
  return GRIDLOCK;
}

function buildSegment(segmentId, name, speed, flow, occ) {
  validateObservation(speed, flow, occ);
  const score = scoreFor(speed, flow, occ);
  return { id: segmentId, name, speed, flow, occ, score, status: classify(score) };
}

function withObservation(segment, speed, flow, occ) {
  validateObservation(speed, flow, occ);
  const score = scoreFor(speed, flow, occ);
  return { ...segment, speed, flow, occ, score, status: classify(score) };
}

function isStatus(value) {
  return Object.prototype.hasOwnProperty.call(STATUS_INDEX, value);
}

module.exports = {
  FREE,
  BUSY,
  HEAVY,
  GRIDLOCK,
  STATUSES,
  STATUS_INDEX,
  SCORE_MAX,
  validateObservation,
  speedGapBp,
  flowPressureBp,
  scoreFor,
  classify,
  buildSegment,
  withObservation,
  isStatus,
};
