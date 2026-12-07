function metrics(kind, size) {
  if (kind === "HOTEL") {
    return { cost: 700 + 200 * size, upkeep: 40 + 10 * size, capacity: 4 * size, appeal: 5 * size };
  }
  if (kind === "RESTAURANT") {
    return { cost: 500 + 150 * size, upkeep: 30 + 8 * size, capacity: 3 * size, appeal: 4 * size };
  }
  if (kind === "WATER") {
    return { cost: 600 + 180 * size, upkeep: 35 + 9 * size, capacity: 2 * size, appeal: 6 * size };
  }
  return { cost: 650 + 220 * size, upkeep: 45 + 11 * size, capacity: 2 * size, appeal: 7 * size };
}

function satisfaction(state, guest, cap, appeal, occupied) {
  let value = 40 + Math.min(30, Math.floor(appeal / 10));
  if (guest.pref === "ANY") {
    value += 10;
  } else if (state.facilities.some((f) => f.kind === guest.pref)) {
    value += 20;
  } else {
    value -= 15;
  }
  if (occupied > cap) {
    value -= (occupied - cap) * 3;
  }
  if (value < 0) {
    return 0;
  }
  if (value > 100) {
    return 100;
  }
  return value;
}

function distribute(state, guest, amount) {
  let candidates = state.facilities;
  if (guest.pref !== "ANY") {
    candidates = state.facilities.filter((f) => f.kind === guest.pref);
  }
  if (candidates.length === 0) {
    return;
  }
  let denom = 0;
  for (const f of candidates) {
    denom += f.appeal;
  }
  if (denom <= 0) {
    return;
  }
  let left = amount;
  let target = candidates[0];
  for (const f of candidates) {
    const share = Math.floor(amount * f.appeal / denom);
    f.income += share;
    left -= share;
    if (f.fid < target.fid) {
      target = f;
    }
  }
  target.income += left;
}

function average(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function score(facility) {
  return facility.income * 100 + facility.appeal * 10 + facility.capacity;
}

module.exports = { metrics, satisfaction, distribute, average, score };
