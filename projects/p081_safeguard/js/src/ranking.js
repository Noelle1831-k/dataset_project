"use strict";

function rankKey(device) {
  return [-device.risk, device.trust, device.id];
}

function compareDevices(left, right) {
  if (left.risk !== right.risk) {
    return left.risk > right.risk ? -1 : 1;
  }
  if (left.trust !== right.trust) {
    return left.trust < right.trust ? -1 : 1;
  }
  if (left.id !== right.id) {
    return left.id < right.id ? -1 : 1;
  }
  return 0;
}

function sortDevices(devices) {
  devices.sort(compareDevices);
  return devices;
}

function topDevices(devices, limit) {
  const ordered = sortDevices(devices);
  if (limit >= ordered.length) {
    return ordered;
  }
  return ordered.slice(0, limit);
}

module.exports = { rankKey, compareDevices, sortDevices, topDevices };
