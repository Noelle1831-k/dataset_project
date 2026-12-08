"use strict";

function rectArea(entry) {
  return entry.w * entry.h;
}

function record(image, entry) {
  image.journal.push(entry);
  return image.journal.length;
}

function rewind(image, steps, repaint) {
  const oldRevision = image.journal.length;
  const target = oldRevision - steps;
  const kept = image.journal.slice(0, target);
  image.mask = new Uint8Array(image.area);
  image.bg = image.baseBg;
  for (let index = 0; index < kept.length; index += 1) {
    repaint(image, kept[index]);
  }
  image.journal = kept;
  return { oldRevision, newRevision: target };
}

function geometricCount(image) {
  return image.journal.filter(
    (entry) => entry.kind === "ERASE" || entry.kind === "RESTORE"
  ).length;
}

function lastKind(image) {
  const count = image.journal.length;
  return count === 0 ? "none" : image.journal[count - 1].kind.toLowerCase();
}

module.exports = { rectArea, record, rewind, geometricCount, lastKind };
