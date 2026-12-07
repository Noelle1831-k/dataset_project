"use strict";

const MAX_DEVICES = 256;

function newState() {
  return { devices: Object.create(null) };
}

function statusFor(risk, trust) {
  if (risk >= 700 || trust <= 150) {
    return 1;
  }
  return 0;
}

function refreshStatus(device) {
  device.status = statusFor(device.risk, device.trust);
  return device.status;
}

function makeDevice(deviceId, trust) {
  return {
    id: deviceId,
    trust: trust,
    risk: 0,
    status: statusFor(0, trust),
    scans: 0,
    lastSev: 0,
  };
}

function findDevice(state, deviceId) {
  if (state.devices[deviceId] === undefined) {
    return null;
  }
  return state.devices[deviceId];
}

function deviceCount(state) {
  return Object.keys(state.devices).length;
}

function snapshot(state) {
  const copied = Object.create(null);
  const ids = Object.keys(state.devices);
  for (let i = 0; i < ids.length; i += 1) {
    const id = ids[i];
    copied[id] = Object.assign({}, state.devices[id]);
  }
  return { devices: copied };
}

function restore(state, saved) {
  state.devices = saved.devices;
}

function formatDevice(device) {
  return "DEV " + device.id + " " + device.trust + " " + device.risk +
    " " + device.status + " " + device.scans + " " + device.lastSev;
}

module.exports = {
  MAX_DEVICES,
  newState,
  statusFor,
  refreshStatus,
  makeDevice,
  findDevice,
  deviceCount,
  snapshot,
  restore,
  formatDevice,
};
