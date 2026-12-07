"use strict";

const BASIS = 10000;

function speedBp(leg) {
  if (leg.dur <= 0) {
    return 0;
  }
  return Math.floor((leg.dist * BASIS) / leg.dur);
}

function faster(left, right) {
  const lhs = left.dist * right.dur;
  const rhs = right.dist * left.dur;
  if (lhs !== rhs) {
    return lhs > rhs;
  }
  if (left.dur !== right.dur) {
    return left.dur < right.dur;
  }
  return left.legId < right.legId;
}

function orderBySpeed(legs) {
  for (let i = 1; i < legs.length; i += 1) {
    const current = legs[i];
    let j = i - 1;
    while (j >= 0 && faster(current, legs[j])) {
      legs[j + 1] = legs[j];
      j -= 1;
    }
    legs[j + 1] = current;
  }
  return legs;
}

function rank(store, mode, k) {
  const legs = orderBySpeed(store.byMode(mode));
  const taken = Math.min(k, legs.length);
  const lines = ["RANK " + taken];
  for (let pos = 0; pos < taken; pos += 1) {
    const leg = legs[pos];
    lines.push("R " + (pos + 1) + " " + leg.legId + " " + speedBp(leg) + " " + leg.dist + " " + leg.dur);
  }
  lines.push("END " + taken);
  return lines;
}

module.exports = { BASIS, speedBp, faster, orderBySpeed, rank };
