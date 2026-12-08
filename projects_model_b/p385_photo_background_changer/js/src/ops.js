"use strict";
// Stateful domain operations, policy gates, and confidence alerts.
const {
  BG_STYLES, MAX_SIDE, coverageBp, createPhoto, isIdentifier,
  scoreAfterRefine, scoreForMask, totalPx,
} = require("./domain");
const {
  ProtocolError, checkKeys, decodeEnum, decodeInt, requireKeys,
} = require("./lexer");

const MAX_STEPS = 100;

function createOperations(repository, journal) {
  function resolve(pairs) {
    const photoId = pairs.id;
    if (!isIdentifier(photoId)) throw new ProtocolError("ARG");
    const photo = repository.get(photoId);
    if (!photo) throw new ProtocolError("NOT_FOUND");
    return photo;
  }

  function commit(photo, edited = true) {
    photo.version += 1;
    if (edited) photo.state = "edited";
    journal.record(photo);
    return photo;
  }

  function alerts(photo) {
    return photo.score < 5000 ? ["ALERT LOW_CONFIDENCE"] : [];
  }

  function register(pairs) {
    const fields = ["id", "width", "height", "subject_px", "bg_style"];
    checkKeys(pairs, fields);
    requireKeys(pairs, fields);
    if (!isIdentifier(pairs.id)) throw new ProtocolError("ARG");
    const width = decodeInt(pairs.width, 1, MAX_SIDE);
    const height = decodeInt(pairs.height, 1, MAX_SIDE);
    const subjectPx = decodeInt(pairs.subject_px, 0, width * height);
    const style = decodeEnum(pairs.bg_style, BG_STYLES);
    if (repository.get(pairs.id)) throw new ProtocolError("DUP_ID");
    const photo = createPhoto(pairs.id, width, height, subjectPx, style);
    if (!repository.add(photo)) throw new ProtocolError("RANGE");
    journal.record(photo);
    const base = coverageBp(subjectPx, width * height);
    return [`OK REGISTER id=${pairs.id} score=${photo.score} coverage_bp=${base}`];
  }

  function mask(pairs) {
    const fields = ["id", "x", "y", "w", "h", "op"];
    checkKeys(pairs, fields);
    requireKeys(pairs, fields);
    const photo = resolve(pairs);
    const x = decodeInt(pairs.x, 0, MAX_SIDE - 1);
    const y = decodeInt(pairs.y, 0, MAX_SIDE - 1);
    const w = decodeInt(pairs.w, 1, MAX_SIDE);
    const h = decodeInt(pairs.h, 1, MAX_SIDE);
    const operation = decodeEnum(pairs.op, ["add", "cut"]);
    if (x >= photo.width || y >= photo.height) {
      throw new ProtocolError("RANGE");
    }
    const area = (Math.min(photo.width, x + w) - x)
      * (Math.min(photo.height, y + h) - y);
    if (area <= 0) throw new ProtocolError("RANGE");
    if (operation === "add") {
      photo.mask_px = Math.min(totalPx(photo), photo.mask_px + area);
    } else {
      photo.mask_px = Math.max(0, photo.mask_px - area);
    }
    photo.score = scoreForMask(photo.mask_px, photo.subject_px);
    commit(photo);
    return [
      `OK MASK id=${photo.photo_id} mask_px=${photo.mask_px} `
      + `score=${photo.score} state=${photo.state}`,
    ].concat(alerts(photo));
  }

  function replace(pairs) {
    checkKeys(pairs, ["id", "bg_style"]);
    requireKeys(pairs, ["id", "bg_style"]);
    const photo = resolve(pairs);
    const style = decodeEnum(pairs.bg_style, BG_STYLES);
    if (photo.mask_px === 0) throw new ProtocolError("EMPTY");
    photo.bg_style = style;
    commit(photo);
    const replaced = totalPx(photo) - photo.mask_px;
    return [
      `OK REPLACE id=${photo.photo_id} bg_style=${style} `
      + `replaced_px=${replaced} score=${photo.score}`,
    ].concat(alerts(photo));
  }

  function refine(pairs) {
    checkKeys(pairs, ["id", "radius", "tolerance"]);
    requireKeys(pairs, ["id", "radius", "tolerance"]);
    const photo = resolve(pairs);
    const radius = decodeInt(pairs.radius, 0, 20);
    const tolerance = decodeInt(pairs.tolerance, 0, 100);
    photo.radius = radius;
    photo.tolerance = tolerance;
    photo.score = scoreAfterRefine(photo.score, radius, tolerance);
    commit(photo);
    return [
      `OK REFINE id=${photo.photo_id} radius=${radius} `
      + `tolerance=${tolerance} score=${photo.score}`,
    ].concat(alerts(photo));
  }

  function rollback(pairs) {
    checkKeys(pairs, ["id", "steps"]);
    const photo = resolve(pairs);
    const steps = decodeInt(pairs.steps === undefined ? "1" : pairs.steps,
      1, MAX_STEPS);
    const snapshot = journal.rewind(photo.photo_id, steps);
    if (!snapshot) throw new ProtocolError("VERSION");
    repository.replace(snapshot);
    return [
      `OK ROLLBACK id=${snapshot.photo_id} version=${snapshot.version} `
      + `state=${snapshot.state} score=${snapshot.score} `
      + `mask_px=${snapshot.mask_px}`,
    ];
  }

  return { register, mask, replace, refine, rollback };
}

module.exports = { createOperations, MAX_STEPS };
