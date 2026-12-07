"use strict";

const { Booking, MAX_DRAW, MIN_FEE, SLOT_COUNT } = require("./store");

const MAX_FEE = 100000;
const MAX_PRICE = 100000;
const MAX_BUDGET = 1000000000;
const WEATHER_NAMES = ["sunny", "clear", "rain", "storm", "heat"];
const WEATHER_BP = [12000, 10800, 8500, 7000, 9500];
const CAPACITY = 20000;

function book(state, hist, ident, genre, fee, draw, slot) {
  if (!state.initialized) {
    return "ERR E_STATE";
  }
  const validFee = fee !== null && fee >= MIN_FEE && fee <= MAX_FEE;
  const validDraw = draw !== null && draw >= 1 && draw <= MAX_DRAW;
  const validSlot = slot !== null && slot >= 1 && slot <= SLOT_COUNT;
  if (!validFee || !validDraw) {
    return "ERR E_ARGS";
  }
  if (!validSlot) {
    return "ERR E_SLOT";
  }
  const existing = state.find(ident);
  if (existing === null) {
    if (state.slotOwner(slot) !== null) {
      return "ERR E_SLOT";
    }
    if (state.count() >= SLOT_COUNT) {
      return "ERR E_LIMIT";
    }
    if (state.budget < fee) {
      return "ERR E_BUDGET";
    }
    hist.record(state.snapshot());
    state.bookings.push(new Booking(ident, genre, fee, draw, slot));
    state.budget -= fee;
    state.spent += fee;
    return "OK book " + ident + " slot=" + slot + " fee=" + fee;
  }
  const other = state.slotOwner(slot);
  if (other !== null && other.id !== ident) {
    return "ERR E_SLOT";
  }
  const net = fee - existing.fee;
  if (state.budget - net < 0) {
    return "ERR E_BUDGET";
  }
  hist.record(state.snapshot());
  state.budget -= net;
  state.spent += net;
  existing.genre = genre;
  existing.fee = fee;
  existing.draw = draw;
  existing.slot = slot;
  return "OK update " + ident + " slot=" + slot + " fee=" + fee;
}

function cancel(state, hist, ident) {
  if (!state.initialized) {
    return "ERR E_STATE";
  }
  const target = state.find(ident);
  if (target === null) {
    return "ERR E_NOID";
  }
  const refund = Math.floor((target.fee * 90) / 100);
  hist.record(state.snapshot());
  state.bookings = state.bookings.filter((item) => item.id !== ident);
  state.budget += refund;
  state.spent -= refund;
  return "OK cancel " + ident + " refund=" + refund;
}

function setPrice(state, hist, cents) {
  if (!state.initialized) {
    return "ERR E_STATE";
  }
  if (cents === null || cents < 0 || cents > MAX_PRICE) {
    return "ERR E_PRICE";
  }
  hist.record(state.snapshot());
  state.priceCents = cents;
  return "OK price " + cents;
}

function demandBp(price) {
  if (price <= 6000) {
    const value = 10000 + Math.floor((6000 - price) / 6);
    return Math.min(13000, value);
  }
  const value = 10000 - Math.floor((price - 6000) / 3);
  return Math.max(2500, value);
}

function simulateDay(state) {
  const day = state.day + 1;
  const weather = day % 5;
  const weatherBp = WEATHER_BP[weather];
  const compBp = day % 7 === 3 ? 6000 : 10000;
  const repBp = 7000 + state.reputation * 60;
  const raw = Math.floor((state.drawSum() * weatherBp) / 10000);
  let attendance = Math.floor((raw * demandBp(state.priceCents)) / 10000);
  attendance = Math.floor((attendance * repBp) / 10000);
  attendance = Math.floor((attendance * compBp) / 10000);
  if (attendance > CAPACITY) {
    attendance = CAPACITY;
  }
  const revenue = attendance * state.priceCents;
  let delta = 0;
  const crowd = Math.floor((attendance * 10000) / CAPACITY);
  if (crowd >= 8500) {
    delta += 3;
  } else if (crowd >= 5000) {
    delta += 1;
  } else if (crowd < 1500) {
    delta -= 2;
  }
  if (state.priceCents > 12000) {
    delta -= 2;
  } else if (state.priceCents < 2000) {
    delta += 1;
  }
  if (weather === 3) {
    delta -= 1;
  }
  if (state.count() === 0) {
    delta -= 2;
  }
  state.day = day;
  state.tickets += attendance;
  state.revenueCents += revenue;
  state.budget += Math.floor(revenue / 100);
  state.reputation = Math.max(0, Math.min(100, state.reputation + delta));
  return { weather, tickets: attendance, revenue, delta };
}

function step(state, hist, days, formatter) {
  if (!state.initialized) {
    return ["ERR E_STATE"];
  }
  if (days === null || days < 1 || days > 30) {
    return ["ERR E_DAYS"];
  }
  hist.record(state.snapshot());
  const lines = [];
  let totalTickets = 0;
  let totalRevenue = 0;
  for (let count = 0; count < days; count += 1) {
    const metrics = simulateDay(state);
    totalTickets += metrics.tickets;
    totalRevenue += metrics.revenue;
    lines.push(formatter(state.day, metrics));
  }
  lines.push("STEP days=" + days + " tickets=" + totalTickets
    + " revenue_cents=" + totalRevenue + " rep=" + state.reputation
    + " day=" + state.day);
  return lines;
}

module.exports = {
  MAX_FEE,
  MAX_PRICE,
  MAX_BUDGET,
  WEATHER_NAMES,
  CAPACITY,
  book,
  cancel,
  setPrice,
  demandBp,
  simulateDay,
  step
};
