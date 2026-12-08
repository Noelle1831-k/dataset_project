"use strict";

const TYPE_LINEAR = "linear";
const TYPE_RADIAL = "radial";
const MAX_STOPS = 16;

function pad2(value) {
  /** Render one colour channel as two uppercase hexadecimal digits. */
  return value.toString(16).toUpperCase().padStart(2, "0");
}

function formatColor(rgb) {
  return pad2(rgb[0]) + pad2(rgb[1]) + pad2(rgb[2]);
}

function makeStop(pos, rgb, alpha) {
  /** Build an immutable-position colour stop. */
  return { pos: pos, rgb: rgb, alpha: alpha };
}

function makeGradient(gid, gtype, angle, opacity = 100, stops = []) {
  /** Build a gradient entity with its stop invariants attached. */
  return {
    gid: gid,
    type: gtype,
    angle: angle,
    opacity: opacity,
    stops: stops,
    find(pos) {
      for (let index = 0; index < this.stops.length; index += 1) {
        if (this.stops[index].pos === pos) {
          return this.stops[index];
        }
      }
      return null;
    },
    putStop(stop) {
      const existing = this.find(stop.pos);
      if (existing !== null) {
        existing.rgb = stop.rgb;
        existing.alpha = stop.alpha;
        return false;
      }
      this.stops.push(stop);
      this.stops.sort((left, right) => left.pos - right.pos);
      return true;
    },
    dropStop(pos) {
      const existing = this.find(pos);
      if (existing === null) {
        return false;
      }
      this.stops = this.stops.filter((stop) => stop.pos !== pos);
      return true;
    },
    describe() {
      const stops = this.stops.length;
      return `id=${this.gid} type=${this.type} angle=${this.angle} stops=${stops} opacity=${this.opacity}`;
    },
  };
}

module.exports = { TYPE_LINEAR, TYPE_RADIAL, MAX_STOPS, formatColor, makeStop, makeGradient };
