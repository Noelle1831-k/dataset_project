"use strict";

const store = require("./store");

const MAX_DEPTH = 64;
const MUTATING = ["CANVAS", "ADD", "MOVE", "STYLE", "LINK", "DEL"];

function shouldRecord(cmd) {
  for (let i = 0; i < MUTATING.length; i += 1) {
    if (MUTATING[i] === cmd) {
      return true;
    }
  }
  return false;
}

function snapshot(canvas, cmd) {
  return {
    cmd,
    width: canvas.width,
    height: canvas.height,
    nextLayer: canvas.nextLayer,
    elements: canvas.snapshotElements(),
    links: store.cloneLinks(canvas.links),
    linkCount: canvas.linkCount,
    order: canvas.order.slice(),
  };
}

function push(stack, frame) {
  stack.push(frame);
  while (stack.length > MAX_DEPTH) {
    stack.shift();
  }
  return stack.length;
}

function replay(canvas, frame) {
  canvas.width = frame.width;
  canvas.height = frame.height;
  canvas.nextLayer = frame.nextLayer;
  canvas.restoreElements(frame.elements);
  canvas.links = store.cloneLinks(frame.links);
  canvas.linkCount = store.countLinkPairs(canvas.links);
  canvas.order = frame.order.slice();
  return frame.cmd;
}

function cmdUndo(canvas, args, stack) {
  if (args.length !== 0) {
    return "ERR BAD_ARG";
  }
  if (stack.length === 0) {
    return "ERR EMPTY_HISTORY";
  }
  const frame = stack.pop();
  const name = replay(canvas, frame);
  return "OK UNDO " + name;
}

function depth(stack) {
  return stack.length;
}

module.exports = { MAX_DEPTH, shouldRecord, snapshot, push, replay, cmdUndo, depth };
