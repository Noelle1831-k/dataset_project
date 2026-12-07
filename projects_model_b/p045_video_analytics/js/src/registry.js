"use strict";

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const feeds = new Map();

  function get(cam) {
    const feed = feeds.get(cam);
    return feed === undefined ? null : feed;
  }

  function add(feed) {
    if (feeds.has(feed.cam)) {
      return false;
    }
    feeds.set(feed.cam, feed);
    return true;
  }

  function drop(cam) {
    const feed = get(cam);
    feeds.delete(cam);
    return feed;
  }

  function reset() {
    feeds.clear();
  }

  function ordered() {
    return Array.from(feeds.values()).sort((left, right) => compareIds(left.cam, right.cam));
  }

  function size() {
    return feeds.size;
  }

  function totals() {
    let count = 0;
    let dwell = 0;
    let motion = 0;
    feeds.forEach((feed) => {
      count += feed.count;
      dwell += feed.dwell;
      motion += feed.motion;
    });
    return [count, dwell, motion];
  }

  return { get, add, drop, reset, ordered, size, totals };
}

module.exports = { createRegistry, compareIds };
