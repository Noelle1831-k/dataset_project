"use strict";

const { FORMATS, MODES } = require("./lexer");
const MAX_DIM = 20000;

function buildRecord(ident, width, height, fmt, mode) {
  if (width < 1 || width > MAX_DIM || height < 1 || height > MAX_DIM) {
    return null;
  }
  if (!FORMATS.includes(fmt) || !MODES.includes(mode)) {
    return null;
  }
  return {
    ident, width, height, fmt, mode,
    outW: 0, outH: 0, resized: false
  };
}

function effectiveSize(record) {
  if (record.outW > 0 && record.outH > 0) {
    return [record.outW, record.outH];
  }
  return [record.width, record.height];
}

function recordArea(record) {
  const [width, height] = effectiveSize(record);
  return width * height;
}

function computeResize(record, targetW, targetH) {
  if (record.mode === "STRETCH" || record.mode === "CROP") {
    return [targetW, targetH];
  }
  const scaleW = Math.floor((targetW * 10000) / record.width);
  const scaleH = Math.floor((targetH * 10000) / record.height);
  const scale = Math.min(scaleW, scaleH);
  const outW = Math.max(1, Math.floor((record.width * scale) / 10000));
  const outH = Math.max(1, Math.floor((record.height * scale) / 10000));
  return [outW, outH];
}

function recordToState(record) {
  return [record.ident, record.width, record.height, record.fmt, record.mode,
    record.outW, record.outH, record.resized ? 1 : 0];
}

function recordFromState(state) {
  return {
    ident: state[0], width: state[1], height: state[2], fmt: state[3],
    mode: state[4], outW: state[5], outH: state[6], resized: state[7] === 1
  };
}

module.exports = { MAX_DIM, buildRecord, effectiveSize, recordArea, computeResize, recordToState, recordFromState };
