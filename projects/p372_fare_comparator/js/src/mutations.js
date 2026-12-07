const parser = require("./parser");

function makePlan(tokens, start) {
  const base = parser.parseInteger(tokens[start], 0, 100000);
  const perKm = parser.parseInteger(tokens[start + 1], 0, 100000);
  const perMin = parser.parseInteger(tokens[start + 2], 0, 100000);
  const discount = parser.parseInteger(tokens[start + 3], 0, 9000);
  if (base === null || perKm === null || perMin === null || discount === null) {
    return { error: "RANGE" };
  }
  return { base, perKm, perMin, discount, error: null };
}

function parseAdd(tokens) {
  if (tokens.length !== 7) {
    return { error: "ARGS" };
  }
  const planId = tokens[1];
  if (!parser.validId(planId)) {
    return { error: "ID" };
  }
  const mode = parser.normalizeMode(tokens[2]);
  if (mode === null || mode === "ALL") {
    return { error: "MODE" };
  }
  const values = makePlan(tokens, 3);
  if (values.error !== null) {
    return values;
  }
  return { plan: { id: planId, mode, base: values.base, perKm: values.perKm, perMin: values.perMin, discount: values.discount }, error: null };
}

function parseUpdate(tokens) {
  if (tokens.length !== 6) {
    return { error: "ARGS" };
  }
  const planId = tokens[1];
  if (!parser.validId(planId)) {
    return { error: "ID" };
  }
  const values = makePlan(tokens, 2);
  if (values.error !== null) {
    return values;
  }
  return { id: planId, values, error: null };
}

function parseTrip(tokens) {
  if (tokens.length !== 5) {
    return { error: "ARGS" };
  }
  const tripId = tokens[1];
  if (!parser.validId(tripId)) {
    return { error: "ID" };
  }
  const distance = parser.parseInteger(tokens[2], 0, 10000000);
  const duration = parser.parseInteger(tokens[3], 0, 86400);
  const passengers = parser.parseInteger(tokens[4], 1, 8);
  if (distance === null || duration === null || passengers === null) {
    return { error: "RANGE" };
  }
  return { trip: { id: tripId, distance, duration, passengers }, error: null };
}

function addPlan(store, history, tokens) {
  const parsed = parseAdd(tokens);
  if (parsed.error !== null) {
    return parsed.error;
  }
  if (store.hasPlan(parsed.plan.id)) {
    return "DUPLICATE";
  }
  const error = store.putPlan(parsed.plan);
  if (error !== null) {
    return error;
  }
  history.record("ADD", parsed.plan.id, null);
  return null;
}

function updatePlan(store, history, tokens) {
  const parsed = parseUpdate(tokens);
  if (parsed.error !== null) {
    return parsed.error;
  }
  const current = store.getPlan(parsed.id);
  if (current === undefined) {
    return "NOT_FOUND";
  }
  const replacement = { ...current, ...parsed.values };
  const error = store.putPlan(replacement);
  if (error !== null) {
    return error;
  }
  history.record("UPDATE", parsed.id, current);
  return null;
}

function deletePlan(store, history, tokens) {
  if (tokens.length !== 2) {
    return "ARGS";
  }
  const planId = tokens[1];
  if (!parser.validId(planId)) {
    return "ID";
  }
  const current = store.getPlan(planId);
  if (current === undefined) {
    return "NOT_FOUND";
  }
  history.record("DEL", planId, current);
  store.removePlan(planId);
  return null;
}

function addTrip(store, history, tokens) {
  const parsed = parseTrip(tokens);
  if (parsed.error !== null) {
    return parsed.error;
  }
  if (store.getTrip(parsed.trip.id) !== undefined) {
    return "DUPLICATE";
  }
  const error = store.addTrip(parsed.trip);
  if (error !== null) {
    return error;
  }
  history.record("TRIP", parsed.trip.id, null);
  return null;
}

module.exports = { parseAdd, parseUpdate, parseTrip, addPlan, updatePlan, deletePlan, addTrip };
