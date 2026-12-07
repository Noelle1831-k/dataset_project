const store = require("./store");
const { failure } = require("./parser");

function createScale(state, hist, req) {
  if (!req.arity(5)) {
    return failure(req);
  }
  const id = req.ident(1);
  const root = req.ranged(2, 0, 11);
  const lo = req.ranged(3, 0, 8);
  const hi = req.ranged(4, 0, 8);
  if (req.error) {
    return failure(req);
  }
  if (lo > hi) {
    return "ERR DOMAIN";
  }
  if (state.find(id) !== null) {
    return "ERR DUP_ID";
  }
  if (state.isFull()) {
    return "ERR FULL";
  }
  hist.push(state);
  state.insert(new store.Scale(id, root, lo, hi));
  return "OK CREATED " + id;
}

function addDegree(state, hist, req) {
  if (!req.arity(3)) {
    return failure(req);
  }
  const id = req.ident(1);
  const semitone = req.ranged(2, 0, 11);
  if (req.error) {
    return failure(req);
  }
  const scale = state.find(id);
  if (scale === null) {
    return "ERR NOENT";
  }
  if (scale.count() >= store.MAX_DEGREES) {
    return "ERR FULL";
  }
  if (scale.degrees.indexOf(semitone) >= 0) {
    return "ERR DUP_DEGREE";
  }
  hist.push(state);
  scale.addDegree(semitone);
  return "OK ADDED " + id + " " + scale.count();
}

function setDegree(state, hist, req) {
  if (!req.arity(4)) {
    return failure(req);
  }
  const id = req.ident(1);
  const index = req.integer(2);
  const semitone = req.ranged(3, 0, 11);
  if (req.error) {
    return failure(req);
  }
  const scale = state.find(id);
  if (scale === null) {
    return "ERR NOENT";
  }
  if (index < 1 || index > scale.count()) {
    return "ERR NOENT";
  }
  if (scale.degrees.indexOf(semitone) >= 0 && scale.degrees[index - 1] !== semitone) {
    return "ERR DUP_DEGREE";
  }
  hist.push(state);
  scale.replaceDegree(index - 1, semitone);
  return "OK SET " + id + " " + scale.count();
}

function deleteDegree(state, hist, req) {
  if (!req.arity(3)) {
    return failure(req);
  }
  const id = req.ident(1);
  const index = req.integer(2);
  if (req.error) {
    return failure(req);
  }
  const scale = state.find(id);
  if (scale === null) {
    return "ERR NOENT";
  }
  if (index < 1 || index > scale.count()) {
    return "ERR NOENT";
  }
  hist.push(state);
  scale.removeDegree(index - 1);
  return "OK DELETED " + id + " " + scale.count();
}

function setRange(state, hist, req) {
  if (!req.arity(4)) {
    return failure(req);
  }
  const id = req.ident(1);
  const lo = req.ranged(2, 0, 8);
  const hi = req.ranged(3, 0, 8);
  if (req.error) {
    return failure(req);
  }
  if (lo > hi) {
    return "ERR DOMAIN";
  }
  const scale = state.find(id);
  if (scale === null) {
    return "ERR NOENT";
  }
  hist.push(state);
  scale.lo = lo;
  scale.hi = hi;
  return "OK RANGE " + id + " " + lo + " " + hi;
}

module.exports = { createScale, addDegree, setDegree, deleteDegree, setRange };
