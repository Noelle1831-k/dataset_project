"use strict";

const DEVICE_TYPES = ["laptop", "mobile", "server"];
const POSTURE_MIN = 0;
const POSTURE_MAX = 100;
const SEV_MIN = 1;
const SEV_MAX = 5;
const RISK_MAX = 10000;
const QUARANTINE_RISK = 7000;
const PENALTY_PER_SEV = 260;
const PENALTY_CAP = 4000;
const DEPTH_MIN = 1;
const DEPTH_MAX = 3;
const STEPS_MIN = 1;
const STEPS_MAX = 100;

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function isDeviceType(devType) {
  return DEVICE_TYPES.indexOf(devType) >= 0;
}

function recompute(device) {
  const penalty = clamp(PENALTY_PER_SEV * device.sevSum, 0, PENALTY_CAP);
  const base = (POSTURE_MAX - device.posture) * 100;
  device.risk = clamp(base + penalty, 0, RISK_MAX);
  device.blocked = device.risk >= QUARANTINE_RISK ? 1 : 0;
}

function createDevice(devId, devType, posture, seq) {
  const device = {
    devId,
    devType,
    posture,
    sevSum: 0,
    threats: 0,
    risk: 0,
    blocked: 0,
    seq,
  };
  recompute(device);
  return device;
}

function toState(device) {
  return [
    device.devId,
    device.devType,
    device.posture,
    device.sevSum,
    device.threats,
    device.risk,
    device.blocked,
    device.seq,
  ];
}

function fromState(state) {
  return {
    devId: state[0],
    devType: state[1],
    posture: state[2],
    sevSum: state[3],
    threats: state[4],
    risk: state[5],
    blocked: state[6],
    seq: state[7],
  };
}

function applyPosture(device, posture, seq) {
  device.posture = posture;
  device.seq = seq;
  recompute(device);
  return device;
}

function applyThreat(device, sev, seq) {
  device.sevSum += sev;
  device.threats += 1;
  device.seq = seq;
  recompute(device);
  return device;
}

module.exports = {
  DEVICE_TYPES,
  POSTURE_MIN,
  POSTURE_MAX,
  SEV_MIN,
  SEV_MAX,
  RISK_MAX,
  QUARANTINE_RISK,
  DEPTH_MIN,
  DEPTH_MAX,
  STEPS_MIN,
  STEPS_MAX,
  clamp,
  isDeviceType,
  createDevice,
  toState,
  fromState,
  applyPosture,
  applyThreat,
};
