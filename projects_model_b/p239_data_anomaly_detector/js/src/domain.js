const MAX_POINTS = 64;
const MAX_SERIES = 100;
const STATUS_ACTIVE = "ACTIVE";
const STATUS_FLAGGED = "FLAGGED";
const STATUS_CLEAN = "CLEAN";

class Entity {
  constructor(ident, name, baseline, threshold) {
    this.ident = ident;
    this.name = name;
    this.baseline = baseline;
    this.threshold = threshold;
    this.points = [];
    this.revision = 0;
  }
  addPoint(value) {
    if (this.points.length >= MAX_POINTS) return false;
    this.points.push(value);
    this.revision += 1;
    return true;
  }
  deviation(value) {
    const gap = value - this.baseline;
    return gap < 0 ? -gap : gap;
  }
  anomalyCount() {
    let total = 0;
    for (const value of this.points) if (this.deviation(value) > this.threshold) total += 1;
    return total;
  }
  clone() {
    const copy = new Entity(this.ident, this.name, this.baseline, this.threshold);
    copy.points = this.points.slice();
    copy.revision = this.revision;
    return copy;
  }
  status() {
    return this.anomalyCount() > 0 ? STATUS_FLAGGED : STATUS_CLEAN;
  }
}

function makeEntity(ident, name, baseline, threshold) {
  if (!ident || !name || threshold < 1 || threshold > 1000000) throw new Error("bounds");
  if (baseline < -1000000 || baseline > 1000000) throw new Error("bounds");
  return new Entity(ident, name, baseline, threshold);
}

module.exports = { Entity, makeEntity, MAX_POINTS, MAX_SERIES, STATUS_ACTIVE, STATUS_FLAGGED, STATUS_CLEAN };
