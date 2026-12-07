/* Racing entities and integer-only physics rules. */

const FINISH_LINE = 12000;
const START_ENERGY = 1000;
const LOW_ENERGY = 250;

const STATUS = Object.freeze({
  READY: "READY",
  ACTIVE: "ACTIVE",
  LOW: "LOW",
  FINISHED: "FINISHED",
});

const CRAFT_PROFILE = Object.freeze({
  VECTOR: [20, 25],
  PHOTON: [35, 10],
  NEBULA: [25, 20],
});

const STATUSES = Object.values(STATUS);

function createRacer(racerId, craft, accel, handling) {
  return {
    racerId,
    craft,
    accel,
    handling,
    distance: 0,
    energy: START_ENERGY,
    status: STATUS.READY,
    runs: 0,
    bestGain: 0,
  };
}

function cloneRacer(racer) {
  return { ...racer };
}

function capacity(racer) {
  const profile = CRAFT_PROFILE[racer.craft];
  return racer.accel * 25 + profile[0] + racer.handling * 10 + profile[1];
}

function segmentGain(racer, throttle, steer) {
  const raw = capacity(racer) * throttle - Math.abs(steer) * 12 * throttle;
  return Math.max(25, raw);
}

function energyCost(racer, throttle, steer) {
  const raw = throttle * 30 + Math.abs(steer) * 10 - racer.handling * 2;
  return Math.max(5, raw);
}

function statusFor(distance, energy) {
  if (distance >= FINISH_LINE) {
    return STATUS.FINISHED;
  }
  if (energy <= LOW_ENERGY) {
    return STATUS.LOW;
  }
  return STATUS.ACTIVE;
}

module.exports = {
  FINISH_LINE,
  START_ENERGY,
  LOW_ENERGY,
  STATUS,
  STATUSES,
  CRAFT_PROFILE,
  createRacer,
  cloneRacer,
  capacity,
  segmentGain,
  energyCost,
  statusFor,
};
