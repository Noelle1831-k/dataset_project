"use strict";

// Stateful mutations and policy thresholds for maintenance operations.

const {
  COST_MAX,
  INTERVAL_MAX,
  INTERVAL_MIN,
  MAX_RECORDS,
  MILEAGE_MAX,
  YEAR_MAX,
  YEAR_MIN,
  DomainError,
  buildRecord,
  buildVehicle,
  cloneVehicle,
  dueStatus,
  normalizeType,
} = require("./domain");
const { decodeInt, decodeText, requireKeys } = require("./lexer");

function createOperationEngine(repository, journal) {
  function applyRegister(args) {
    const [idToken, makeToken, yearToken, mileageToken, intervalToken] =
      requireKeys(args, ["id", "make", "year", "mileage", "interval"]);
    const id = decodeText(idToken, 1, 16);
    const make = decodeText(makeToken, 1, 20);
    const year = decodeInt(yearToken, YEAR_MIN, YEAR_MAX);
    const mileage = decodeInt(mileageToken, 0, MILEAGE_MAX);
    const interval = decodeInt(intervalToken, INTERVAL_MIN, INTERVAL_MAX);
    const vehicle = buildVehicle(id, make, year, mileage, interval);
    repository.add(vehicle);
    journal.recordRegister(id);
    return `OK REGISTER id=${id} year=${year} due=${vehicle.due}`;
  }

  function applyService(args) {
    const [idToken, typeToken, kmToken, costToken] = requireKeys(args, [
      "id",
      "type",
      "km",
      "cost",
    ]);
    const id = decodeText(idToken, 1, 16);
    const kind = normalizeType(typeToken);
    const km = decodeInt(kmToken, 0, MILEAGE_MAX);
    const cost = decodeInt(costToken, 0, COST_MAX);
    const vehicle = repository.get(id);
    if (vehicle === undefined) {
      throw new DomainError("NOT_FOUND");
    }
    if (vehicle.services >= MAX_RECORDS) {
      throw new DomainError("CAPACITY");
    }
    const record = buildRecord(vehicle, vehicle.services + 1, kind, km, cost);
    journal.recordService(cloneVehicle(vehicle));
    vehicle.records.push(record);
    vehicle.services += 1;
    vehicle.mileage = km;
    vehicle.cost += cost;
    vehicle.lastType = kind;
    vehicle.due += vehicle.interval;
    return (
      `OK SERVICE id=${id} type=${kind} km=${km} cost=${cost} ` +
      `count=${vehicle.services} due=${vehicle.due}`
    );
  }

  function inspectDue(vehicle) {
    const remaining = vehicle.due - vehicle.mileage;
    return { remaining, status: dueStatus(remaining, vehicle.interval) };
  }

  return { applyRegister, applyService, inspectDue, repository };
}

module.exports = { createOperationEngine };
