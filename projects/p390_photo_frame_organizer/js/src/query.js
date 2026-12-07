"use strict";

const { isLowerIdent, fail } = require("./parser");

function compareIds(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

function matches(frame, category, minRating, tag) {
  if (category !== "*" && frame.category !== category) {
    return false;
  }
  if (frame.rating < minRating) {
    return false;
  }
  if (tag !== "-" && !frame.hasTag(tag)) {
    return false;
  }
  return true;
}

function compareFrames(a, b) {
  if (a.rating !== b.rating) {
    return b.rating - a.rating;
  }
  return compareIds(a.fid, b.fid);
}

function search(store, category, minRating, tag) {
  if (category !== "*" && !isLowerIdent(category)) {
    return { head: fail("SYNTAX"), lines: [] };
  }
  if (tag !== "-" && !isLowerIdent(tag)) {
    return { head: fail("SYNTAX"), lines: [] };
  }
  const hits = [];
  for (const frame of store.allFrames()) {
    if (matches(frame, category, minRating, tag)) {
      hits.push(frame);
    }
  }
  hits.sort(compareFrames);
  const lines = [];
  for (const frame of hits) {
    lines.push("FRAME " + frame.fid + " " + frame.name + " " + frame.category + " " + String(frame.rating));
  }
  return { head: "FOUND " + String(hits.length), lines };
}

function byCategory(store, category) {
  if (!isLowerIdent(category)) {
    return { head: fail("SYNTAX"), lines: [] };
  }
  const hits = [];
  for (const frame of store.allFrames()) {
    if (frame.category === category) {
      hits.push(frame);
    }
  }
  hits.sort(compareFrames);
  const lines = [];
  for (const frame of hits) {
    lines.push("CAT " + category + " " + frame.fid + " " + String(frame.rating));
  }
  return { head: "CATLIST " + String(hits.length), lines };
}

function tagScan(store, tag) {
  if (!isLowerIdent(tag)) {
    return { head: fail("SYNTAX"), lines: [] };
  }
  const ids = [];
  for (const frame of store.allFrames()) {
    if (frame.hasTag(tag)) {
      ids.push(frame.fid);
    }
  }
  ids.sort(compareIds);
  const lines = [];
  for (const fid of ids) {
    lines.push("TAGGED " + tag + " " + fid);
  }
  return { head: "TAGSCAN " + String(ids.length), lines };
}

function photoLookup(store, photo) {
  if (!isLowerIdent(photo)) {
    return fail("SYNTAX");
  }
  if (store.photos.has(photo)) {
    return "PHOTO " + photo + " " + store.photos.get(photo);
  }
  return fail("NO_PHOTO");
}

module.exports = { search, byCategory, tagScan, photoLookup, matches, compareIds, compareFrames };
