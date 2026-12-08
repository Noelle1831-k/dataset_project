"use strict";

const { ALERT_LEVEL, cameraRisk } = require("./domain");

function meanScore(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < values.length; i += 1) {
    total += values[i];
  }
  return Math.floor(total / values.length);
}

function medianScore(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentileNearest(values, percentile) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((percentile * ordered.length + 99) / 100);
  let index = rank - 1;
  if (index < 0) {
    index = 0;
  }
  if (index >= ordered.length) {
    index = ordered.length - 1;
  }
  return ordered[index];
}

function renderCamera(camera) {
  return (
    `CAM id=${camera.cid} zone=${camera.zone} status=${camera.status} ` +
    `priority=${camera.priority} risk=${cameraRisk(camera)} ` +
    `events=${camera.events} alerts=${camera.alerts}`
  );
}

function buildReport(registry) {
  const cameras = registry.values();
  const counts = registry.stateCounts();
  const values = cameras.map((camera) => cameraRisk(camera));
  let highrisk = 0;
  for (let i = 0; i < cameras.length; i += 1) {
    if (cameras[i] && cameraRisk(cameras[i]) >= ALERT_LEVEL) {
      highrisk += 1;
    }
  }
  return (
    `REPORT cameras=${cameras.length} online=${counts.online} ` +
    `offline=${counts.offline} tampered=${counts.tampered} ` +
    `events=${registry.totalEvents} alerts=${registry.totalAlerts} ` +
    `meanrisk=${meanScore(values)} medianrisk=${medianScore(values)} ` +
    `p90risk=${percentileNearest(values, 90)} highrisk=${highrisk}`
  );
}

module.exports = {
  meanScore,
  medianScore,
  percentileNearest,
  renderCamera,
  buildReport,
};
