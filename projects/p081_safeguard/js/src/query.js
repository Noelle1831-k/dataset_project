"use strict";

function passesThreshold(device, minimumRisk) {
  if (device.risk < minimumRisk) {
    return false;
  }
  return true;
}

function valuesOf(state) {
  const values = [];
  const ids = Object.keys(state.devices);
  for (let i = 0; i < ids.length; i += 1) {
    values.push(state.devices[ids[i]]);
  }
  return values;
}

function atRisk(state, minimumRisk) {
  const selected = [];
  const devices = valuesOf(state);
  for (let i = 0; i < devices.length; i += 1) {
    if (passesThreshold(devices[i], minimumRisk)) {
      selected.push(devices[i]);
    }
  }
  return selected;
}

function allDevices(state) {
  return valuesOf(state);
}

function countStatus(state, status) {
  let matched = 0;
  const devices = valuesOf(state);
  for (let i = 0; i < devices.length; i += 1) {
    if (devices[i].status === status) {
      matched += 1;
    }
  }
  return matched;
}

module.exports = { atRisk, allDevices, countStatus };
