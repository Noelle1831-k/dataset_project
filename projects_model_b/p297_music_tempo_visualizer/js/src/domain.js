"use strict";

const STYLES = ["wave", "bars", "heat"];
const BPM_MIN = 20;
const BPM_MAX = 300;
const BASE_MIN = 40;
const BASE_MAX = 240;
const BARS_MIN = 4;
const BARS_MAX = 32;
const WIDTH_MIN = 8;
const WIDTH_MAX = 64;

function initialValues(baseBpm, bars) {
  const values = [];
  for (let index = 0; index < bars; index += 1) {
    values.push(baseBpm + ((index * 3) % 7) - 3);
  }
  return values;
}

function validStyle(style) {
  return STYLES.includes(style);
}

function createTrack(trackId, baseBpm, bars, style) {
  if (!trackId || trackId.length > 16 || !/[A-Za-z]/.test(trackId[0])) {
    throw new Error("bad id");
  }
  if (!validStyle(style)) throw new Error("bad style");
  if (baseBpm < BASE_MIN || baseBpm > BASE_MAX) throw new Error("bad base");
  if (bars < BARS_MIN || bars > BARS_MAX) throw new Error("bad bars");
  return {
    trackId,
    baseBpm,
    bars,
    style,
    values: initialValues(baseBpm, bars),
    setValue(bar, value) {
      const previous = this.values[bar];
      this.values[bar] = value;
      return previous;
    },
  };
}

function barInRange(track, bar) {
  return bar >= 0 && bar < track.bars;
}

function tempoInRange(value) {
  return value >= BPM_MIN && value <= BPM_MAX;
}

module.exports = {
  STYLES, BPM_MIN, BPM_MAX, BARS_MIN, BARS_MAX, WIDTH_MIN, WIDTH_MAX,
  initialValues, validStyle, createTrack, barInRange, tempoInRange,
};
