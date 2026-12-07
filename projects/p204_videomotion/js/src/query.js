"use strict";

function overlaps(event, low, high) {
  return event.start < high && event.end > low;
}

function queryRange(store, low, high) {
  const selected = [];
  const events = store.allEvents();
  for (const event of events) {
    if (overlaps(event, low, high)) {
      selected.push(event);
    }
  }
  selected.sort((left, right) => {
    if (left.start !== right.start) {
      return left.start - right.start;
    }
    if (left.end !== right.end) {
      return left.end - right.end;
    }
    return left.ident - right.ident;
  });
  return selected;
}

function coveringSpan(events) {
  if (events.length === 0) {
    return 0;
  }
  const ordered = events.slice().sort((left, right) => {
    if (left.start !== right.start) {
      return left.start - right.start;
    }
    return left.ident - right.ident;
  });
  let total = 0;
  let left = ordered[0].start;
  let right = ordered[0].end;
  let index = 1;
  while (index < ordered.length) {
    const item = ordered[index];
    if (item.start <= right) {
      if (item.end > right) {
        right = item.end;
      }
    } else {
      total += right - left;
      left = item.start;
      right = item.end;
    }
    index += 1;
  }
  total += right - left;
  return total;
}

module.exports = { overlaps, queryRange, coveringSpan };
