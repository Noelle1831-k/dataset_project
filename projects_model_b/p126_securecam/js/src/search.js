"use strict";

const { cameraRisk } = require("./domain");
const { compareIds } = require("./registry");

function cameraMatches(camera, zone, status, minrisk) {
  if (zone !== null && camera.zone !== zone) {
    return false;
  }
  if (status !== null && camera.status !== status) {
    return false;
  }
  return cameraRisk(camera) >= minrisk;
}

function compareForMode(left, right, mode) {
  if (mode === "id") {
    return compareIds(left, right);
  }
  if (mode === "events") {
    if (left.events !== right.events) {
      return right.events - left.events;
    }
    return compareIds(left, right);
  }
  const leftRisk = cameraRisk(left);
  const rightRisk = cameraRisk(right);
  if (leftRisk !== rightRisk) {
    return rightRisk - leftRisk;
  }
  return compareIds(left, right);
}

function selectCameras(cameras, zone, status, minrisk, mode, top) {
  const chosen = cameras.filter((camera) => {
    return cameraMatches(camera, zone, status, minrisk);
  });
  chosen.sort((left, right) => compareForMode(left, right, mode));
  return chosen.slice(0, top);
}

module.exports = { cameraMatches, compareForMode, selectCameras };
