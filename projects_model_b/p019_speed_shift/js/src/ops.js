// Stateful racing operations: registration, race setup, shifts, undo.
'use strict';

const lexer = require('./lexer');
const domain = require('./domain');

function err(code) {
  return [domain.ERR[code]];
}

function opRegister(reg, tokens) {
  if (tokens.length !== 5) return err('syntax');
  const carId = tokens[1];
  if (!lexer.isValidId(carId)) return err('arg');
  const top = lexer.decodeBounded(tokens[2], domain.TOP_MIN, domain.TOP_MAX);
  const accel = lexer.decodeBounded(tokens[3], domain.ACC_MIN, domain.ACC_MAX);
  const grip = lexer.decodeBounded(tokens[4], domain.GRIP_MIN, domain.GRIP_MAX);
  if (top === null || accel === null || grip === null) return err('arg');
  const car = domain.buildCar(carId, top, accel, grip);
  if (!reg.addCar(car)) return err('dup');
  return ['OK CAR ' + carId + ' ' + top + ' ' + accel + ' ' + grip];
}

function opRace(reg, tokens) {
  if (tokens.length !== 5) return err('syntax');
  const raceId = tokens[1];
  if (!lexer.isValidId(raceId)) return err('arg');
  const laps = lexer.decodeBounded(tokens[2], domain.LAPS_MIN, domain.LAPS_MAX);
  const track = lexer.decodeBounded(tokens[3], domain.TRACK_MIN, domain.TRACK_MAX);
  const roster = lexer.splitCsv(tokens[4]);
  if (laps === null || track === null || roster === null) return err('arg');
  const entrants = new Map();
  for (const carId of roster) {
    if (!lexer.isValidId(carId) || !reg.hasCar(carId)) return err('arg');
    if (entrants.has(carId)) return err('arg');
    entrants.set(carId, domain.buildEntrant(reg.getCar(carId)));
  }
  if (!reg.addRace({
    id: raceId, laps, track, tick: 0,
    order: Array.from(entrants.keys()), entrants,
  })) {
    return err('dup');
  }
  return ['OK RACE ' + raceId + ' ' + laps + ' ' + track + ' ' + entrants.size];
}

function opShift(reg, jrn, tokens) {
  if (tokens.length !== 4) return err('syntax');
  const race = reg.getRace(tokens[1]);
  if (race === null) return err('missing');
  const carId = tokens[2];
  if (!lexer.isValidId(carId)) return err('arg');
  const gear = lexer.decodeInt(tokens[3]);
  if (gear === null || gear < domain.GEAR_MIN || gear > domain.GEAR_MAX) return err('gear');
  const row = reg.entrant(race, carId);
  if (row === null) return err('missing');
  if (row.finished) return err('over');
  jrn.record(race.id, carId, race.tick, race.entrants);
  const next = domain.advance(row, gear);
  row.speed = next.speed;
  row.dist = next.dist;
  row.gear = next.gear;
  race.tick += 1;
  row.tick = race.tick;
  const laps = domain.lapsFor(next.dist, race.track);
  row.laps = laps < race.laps ? laps : race.laps;
  if (laps >= race.laps) row.finished = true;
  return ['TICK ' + race.tick + ' ' + carId + ' ' + next.speed + ' ' + next.gear + ' ' + next.dist];
}

function opRollback(reg, jrn, tokens) {
  if (tokens.length !== 2) return err('syntax');
  const race = reg.getRace(tokens[1]);
  if (race === null) return err('missing');
  const entry = jrn.rewind(race.id);
  if (entry === null) return err('history');
  race.entrants = entry.entrants;
  race.tick = entry.tick;
  return ['ROLLBACK ' + race.id + ' ' + entry.tick + ' ' + entry.car];
}

function raceIsEmpty(race) {
  return race === null || race === undefined || race.entrants.size === 0;
}

module.exports = { opRegister, opRace, opShift, opRollback, raceIsEmpty };
