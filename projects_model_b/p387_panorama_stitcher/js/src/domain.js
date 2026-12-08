"use strict";

const EXPOSURE_MIN = 0;
const EXPOSURE_MAX = 10000;
const WIDTH_MIN = 1;
const WIDTH_MAX = 20000;
const ROTATION_MIN = -180;
const ROTATION_MAX = 180;
const OVERLAP_MIN = 0;
const OVERLAP_MAX = 100;
const TINT_MIN = -100;
const TINT_MAX = 100;
const MAX_FRAMES = 64;
const MAX_PROJECTS = 64;
const MAX_PLAN_FRAMES = 8;
const MODES = ["linear", "wide", "crop"];
const MODE_FACTOR = { linear: 100, wide: 120, crop: 85 };
const MODE_BAND = { linear: "STRIP", wide: "WIDE", crop: "CROP" };

function inRange(value, low, high) {
  return value >= low && value <= high;
}

function clamp(value, low, high) {
  if (value < low) return low;
  if (value > high) return high;
  return value;
}

function floorDiv(a, b) {
  if (b <= 0) return 0;
  return Math.floor(a / b);
}

function gradeFor(quality) {
  if (quality >= 8000) return "PRISTINE";
  if (quality >= 6000) return "GOOD";
  if (quality >= 3000) return "FAIR";
  return "POOR";
}

function createFrame(fid, width, height, exposure, rotation, overlap, tint) {
  return { fid, width, height, exposure, rotation, overlap, tint };
}

function copyFrame(frame) {
  return {
    fid: frame.fid,
    width: frame.width,
    height: frame.height,
    exposure: frame.exposure,
    rotation: frame.rotation,
    overlap: frame.overlap,
    tint: frame.tint,
  };
}

function createProject(pid, band, mode, width, height, pixels, quality, grade, frameIds) {
  return {
    pid,
    band,
    mode,
    width,
    height,
    pixels,
    quality,
    grade,
    frameIds: frameIds.slice(),
  };
}

function copyProject(project) {
  return {
    pid: project.pid,
    band: project.band,
    mode: project.mode,
    width: project.width,
    height: project.height,
    pixels: project.pixels,
    quality: project.quality,
    grade: project.grade,
    frameIds: project.frameIds.slice(),
  };
}

module.exports = {
  EXPOSURE_MIN,
  EXPOSURE_MAX,
  WIDTH_MIN,
  WIDTH_MAX,
  ROTATION_MIN,
  ROTATION_MAX,
  OVERLAP_MIN,
  OVERLAP_MAX,
  TINT_MIN,
  TINT_MAX,
  MAX_FRAMES,
  MAX_PROJECTS,
  MAX_PLAN_FRAMES,
  MODES,
  MODE_FACTOR,
  MODE_BAND,
  inRange,
  clamp,
  floorDiv,
  gradeFor,
  createFrame,
  copyFrame,
  createProject,
  copyProject,
};
