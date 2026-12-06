// Create/update/delete transitions with invariant checks and undo frames.
const {
  MODALITIES, FIELDS, AREA_MIN, AREA_MAX, BP_MIN, BP_MAX,
  COUNT_MIN, COUNT_MAX, AGE_MIN, AGE_MAX, clamp, parseInteger,
} = require("./parser");
const { Study, Lesion } = require("./store");

function cmdStudy(store, args) {
  if (args.length !== 4) {
    return "ERR ARG";
  }
  const sid = args[0];
  const modality = args[1];
  const region = args[3];
  const age = parseInteger(args[2]);
  if (age === null) {
    return "ERR ARG";
  }
  if (MODALITIES.indexOf(modality) < 0) {
    return "ERR SYNTAX";
  }
  if (age < AGE_MIN || age > AGE_MAX) {
    return "ERR RANGE";
  }
  if (store.hasStudy(sid)) {
    return "ERR DUP_ID";
  }
  store.addStudy(new Study(sid, modality, age, region));
  return "OK STUDY " + sid;
}

function cmdLesion(store, args) {
  if (args.length !== 6) {
    return "ERR ARG";
  }
  const lid = args[0];
  const sid = args[1];
  const nums = [];
  for (let i = 2; i < 6; i++) {
    const v = parseInteger(args[i]);
    if (v === null) {
      return "ERR ARG";
    }
    nums.push(v);
  }
  const area = nums[0];
  const contrast = nums[1];
  const margin = nums[2];
  const count = nums[3];
  if (!store.hasStudy(sid)) {
    return "ERR NO_STUDY";
  }
  if (store.hasLesion(lid)) {
    return "ERR DUP_ID";
  }
  if (area < AREA_MIN || area > AREA_MAX || count < COUNT_MIN || count > COUNT_MAX) {
    return "ERR RANGE";
  }
  if (contrast < BP_MIN || contrast > BP_MAX || margin < BP_MIN || margin > BP_MAX) {
    return "ERR RANGE";
  }
  store.addLesion(new Lesion(lid, sid, area, contrast, margin, count));
  store.undo.push({ kind: "uncreate", lid: lid });
  return "OK LESION " + lid;
}

function cmdMeasure(store, args) {
  if (args.length !== 3) {
    return "ERR ARG";
  }
  const da = parseInteger(args[1]);
  const dc = parseInteger(args[2]);
  if (da === null || dc === null) {
    return "ERR ARG";
  }
  const lesion = store.lesions[args[0]];
  if (lesion === undefined) {
    return "ERR NO_LESION";
  }
  store.undo.push({ kind: "restore", lesion: lesion.snapshot() });
  lesion.area = clamp(lesion.area + da, AREA_MIN, AREA_MAX);
  lesion.contrast = clamp(lesion.contrast + dc, BP_MIN, BP_MAX);
  lesion.recompute();
  return "OK MEASURE " + lesion.lid + " " + lesion.sevBp;
}

function applyField(lesion, field, value) {
  if (field === "area") {
    lesion.area = clamp(value, AREA_MIN, AREA_MAX);
  } else if (field === "contrast") {
    lesion.contrast = clamp(value, BP_MIN, BP_MAX);
  } else if (field === "margin") {
    lesion.margin = clamp(value, BP_MIN, BP_MAX);
  } else {
    lesion.count = clamp(value, COUNT_MIN, COUNT_MAX);
  }
  lesion.recompute();
}

function cmdUpdate(store, args) {
  if (args.length !== 3) {
    return "ERR ARG";
  }
  const lid = args[0];
  const field = args[1];
  const value = parseInteger(args[2]);
  if (value === null) {
    return "ERR ARG";
  }
  if (FIELDS.indexOf(field) < 0) {
    return "ERR SYNTAX";
  }
  const lesion = store.lesions[lid];
  if (lesion === undefined) {
    return "ERR NO_LESION";
  }
  store.undo.push({ kind: "restore", lesion: lesion.snapshot() });
  applyField(lesion, field, value);
  return "OK UPDATE " + lid + " " + field;
}

function cmdDelete(store, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const lesion = store.removeLesion(args[0]);
  if (lesion === null) {
    return "ERR NO_LESION";
  }
  store.undo.push({ kind: "undelete", lesion: lesion.snapshot() });
  return "OK DELETE " + lesion.lid;
}

module.exports = { cmdStudy, cmdLesion, cmdMeasure, cmdUpdate, cmdDelete, applyField };
