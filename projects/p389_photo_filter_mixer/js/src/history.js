"use strict";

const MAX_HISTORY = 16;

function canPush(img) {
  return img.history.length < MAX_HISTORY;
}

function pushSnapshot(img) {
  if (!canPush(img)) {
    return false;
  }
  img.history.push(img.px.slice());
  return true;
}

function undo(img) {
  if (img.history.length === 0) {
    return false;
  }
  img.px = img.history.pop();
  bump(img);
  return true;
}

function bump(img) {
  img.rev += 1;
  return img.rev;
}

function revision(img) {
  return img.rev;
}

function depth(img) {
  return img.history.length;
}

function summary(img) {
  return "rev=" + revision(img) + " hist=" + depth(img);
}

module.exports = { MAX_HISTORY, canPush, pushSnapshot, undo, bump, revision, depth, summary };
