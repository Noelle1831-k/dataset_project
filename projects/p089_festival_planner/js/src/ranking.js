"use strict";

function rankKey(booking) {
  return { value: booking.value(), draw: booking.draw, id: booking.id };
}

function compareBooking(left, right) {
  const leftValue = left.value();
  const rightValue = right.value();
  if (leftValue !== rightValue) {
    return rightValue - leftValue;
  }
  if (left.draw !== right.draw) {
    return right.draw - left.draw;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function ranked(state) {
  return state.bookings.slice().sort(compareBooking);
}

function topLines(state, k) {
  if (!state.initialized) {
    return ["ERR E_STATE"];
  }
  const ordered = ranked(state);
  let limit = k;
  if (limit > ordered.length) {
    limit = ordered.length;
  }
  const lines = ["TOP " + limit];
  let index = 0;
  let rank = 1;
  while (index < limit) {
    const booking = ordered[index];
    lines.push("rank=" + rank + " id=" + booking.id
      + " value=" + booking.value() + " draw=" + booking.draw
      + " slot=" + booking.slot);
    index += 1;
    rank += 1;
  }
  return lines;
}

function bestValue(state) {
  if (state.bookings.length === 0) {
    return null;
  }
  return ranked(state)[0];
}

function valueBuckets(state) {
  const buckets = {};
  for (let index = 0; index < state.bookings.length; index += 1) {
    const score = state.bookings[index].value();
    const band = Math.floor(score / 1000);
    if (buckets[band] === undefined) {
      buckets[band] = 1;
    } else {
      buckets[band] += 1;
    }
  }
  return buckets;
}

function comparePair(left, right) {
  const order = compareBooking(left, right);
  if (order < 0) {
    return -1;
  }
  if (order > 0) {
    return 1;
  }
  return 0;
}

module.exports = { rankKey, compareBooking, ranked, topLines, bestValue, valueBuckets, comparePair };
