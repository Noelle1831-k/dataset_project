"use strict";

const { isLowerIdent, fail } = require("./parser");
const { Frame, Category } = require("./store");

function addFrame(store, history, fid, name, category, width, height, rating) {
  if (!isLowerIdent(fid) || !isLowerIdent(name)) {
    return fail("SYNTAX");
  }
  if (!isLowerIdent(category)) {
    return fail("SYNTAX");
  }
  if (store.getFrame(fid) !== null) {
    return fail("DUP_ID");
  }
  const cat = store.getCategory(category);
  if (cat === null) {
    return fail("NO_CAT");
  }
  const frame = new Frame(fid, name, category, width, height, rating);
  if (!store.putFrame(frame)) {
    return fail("CAPACITY");
  }
  history.record("FRAME", fid, "-", 0);
  return "OK FRAME " + fid;
}

function addCategory(store, history, name, theme) {
  if (!isLowerIdent(name) || !isLowerIdent(theme)) {
    return fail("SYNTAX");
  }
  if (store.getCategory(name) !== null) {
    return fail("DUP_CAT");
  }
  const category = new Category(name, theme);
  if (!store.putCategory(category)) {
    return fail("CAPACITY");
  }
  history.record("CATEGORY", name, theme, 0);
  return "OK CATEGORY " + name;
}

function addTag(store, history, fid, tag) {
  if (!isLowerIdent(fid) || !isLowerIdent(tag)) {
    return fail("SYNTAX");
  }
  const frame = store.getFrame(fid);
  if (frame === null) {
    return fail("NO_FRAME");
  }
  if (frame.hasTag(tag)) {
    return "TAG EXISTS " + fid + " " + tag;
  }
  frame.addTag(tag);
  store.tagsTotal += 1;
  history.record("TAG", fid, tag, 0);
  return "TAG " + fid + " " + tag;
}

function updateRating(store, history, fid, rating) {
  if (!isLowerIdent(fid)) {
    return fail("SYNTAX");
  }
  const frame = store.getFrame(fid);
  if (frame === null) {
    return fail("NO_FRAME");
  }
  const old = frame.rating;
  frame.rating = rating;
  history.record("UPDATE", fid, String(old), rating);
  return "UPDATED " + fid + " " + String(rating);
}

function deleteFrame(store, history, fid) {
  if (!isLowerIdent(fid)) {
    return fail("SYNTAX");
  }
  const frame = store.removeFrame(fid);
  if (frame === null) {
    return fail("NO_FRAME");
  }
  let removed = 0;
  for (const tag of frame.tags) {
    removed += 1;
  }
  const entry = history.record("DELETE", fid, String(frame.rating), removed);
  history.attach(entry, frame);
  return "DELETED " + fid;
}

function applyFrame(store, history, photo, fid) {
  if (!isLowerIdent(photo) || !isLowerIdent(fid)) {
    return fail("SYNTAX");
  }
  const frame = store.getFrame(fid);
  if (frame === null) {
    return fail("NO_FRAME");
  }
  let previous = null;
  if (store.photos.has(photo)) {
    previous = store.photos.get(photo);
  }
  store.photos.set(photo, fid);
  store.applied += 1;
  const entry = history.record("APPLY", photo, fid, 0);
  history.attach(entry, previous);
  return "APPLIED " + photo + " " + fid;
}

function undoLast(store, history) {
  const entry = history.pop();
  if (entry === null) {
    return fail("NO_HISTORY");
  }
  const kind = entry.kind;
  const a = entry.a;
  if (kind === "FRAME") {
    store.removeFrame(a);
  } else if (kind === "CATEGORY") {
    store.removeCategory(a);
  } else if (kind === "TAG") {
    const frame = store.getFrame(a);
    if (frame !== null && frame.dropTag(entry.b)) {
      store.tagsTotal -= 1;
    }
  } else if (kind === "UPDATE") {
    const frame = store.getFrame(a);
    if (frame !== null) {
      frame.rating = parseInt(entry.b, 10);
    }
  } else if (kind === "DELETE") {
    const snapshot = entry.snapshot;
    if (snapshot !== undefined && snapshot !== null && store.getFrame(snapshot.fid) === null) {
      store.putFrame(snapshot);
      store.tagsTotal += snapshot.tags.length;
    }
  } else if (kind === "APPLY") {
    const photo = a;
    const previous = entry.snapshot;
    if (store.applied > 0) {
      store.applied -= 1;
    }
    if (previous === undefined || previous === null) {
      store.photos.delete(photo);
    } else {
      store.photos.set(photo, previous);
    }
  } else {
    return fail("NO_HISTORY");
  }
  return "UNDO OK " + kind;
}

module.exports = { addFrame, addCategory, addTag, updateRating, deleteFrame, applyFrame, undoLast };
