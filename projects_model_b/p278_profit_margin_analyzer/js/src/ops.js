"use strict";

const { ensureKeys, readInt } = require("./lexer");
const {
  MAX_AMOUNT,
  MAX_ENTITIES,
  validId,
  createEntity,
} = require("./domain");

function renderEntity(prefix, entity) {
  return `${prefix} id=${entity.id} revenue=${entity.revenue} cost=${entity.cost} ` +
    `profit=${entity.profit} margin_bps=${entity.bps} grade=${entity.grade} ` +
    `alert=${entity.alert}`;
}

function createOperationEngine(registry, journal) {
  function resolveId(params) {
    if (!validId(params.id)) {
      return { value: null, error: "ERR ARG" };
    }
    return { value: params.id, error: null };
  }

  function register(params) {
    const keyError = ensureKeys(params, ["id", "revenue", "cost"]);
    if (keyError) {
      return [keyError];
    }
    const idResult = resolveId(params);
    if (idResult.error) {
      return [idResult.error];
    }
    const revenue = readInt(params, "revenue", { required: true, minimum: 0, maximum: MAX_AMOUNT });
    if (revenue.error) {
      return [revenue.error];
    }
    const cost = readInt(params, "cost", { required: true, minimum: 0, maximum: MAX_AMOUNT });
    if (cost.error) {
      return [cost.error];
    }
    if (registry.contains(idResult.value)) {
      return ["ERR DUPLICATE"];
    }
    if (registry.count() >= MAX_ENTITIES) {
      return ["ERR CAPACITY"];
    }
    const entity = createEntity(idResult.value, revenue.value, cost.value);
    if (!registry.add(entity)) {
      return ["ERR DUPLICATE"];
    }
    journal.recordRegister(entity);
    return [renderEntity("OK REGISTER", entity)];
  }

  function update(params) {
    const keyError = ensureKeys(params, ["id", "revenue", "cost"]);
    if (keyError) {
      return [keyError];
    }
    const idResult = resolveId(params);
    if (idResult.error) {
      return [idResult.error];
    }
    const hasRevenue = Object.prototype.hasOwnProperty.call(params, "revenue");
    const hasCost = Object.prototype.hasOwnProperty.call(params, "cost");
    if (!hasRevenue && !hasCost) {
      return ["ERR ARG"];
    }
    const current = registry.find(idResult.value);
    if (current === undefined) {
      return ["ERR NOT_FOUND"];
    }
    const revenue = readInt(params, "revenue", {
      defaultValue: current.revenue, minimum: 0, maximum: MAX_AMOUNT,
    });
    if (revenue.error) {
      return [revenue.error];
    }
    const cost = readInt(params, "cost", {
      defaultValue: current.cost, minimum: 0, maximum: MAX_AMOUNT,
    });
    if (cost.error) {
      return [cost.error];
    }
    const next = createEntity(idResult.value, revenue.value, cost.value);
    journal.recordUpdate(current, next);
    registry.replace(next);
    return [renderEntity("OK UPDATE", next)];
  }

  function remove(params) {
    const keyError = ensureKeys(params, ["id"]);
    if (keyError) {
      return [keyError];
    }
    const idResult = resolveId(params);
    if (idResult.error) {
      return [idResult.error];
    }
    const entity = registry.find(idResult.value);
    if (entity === undefined) {
      return ["ERR NOT_FOUND"];
    }
    journal.recordRemove(entity);
    registry.remove(idResult.value);
    return [`OK REMOVE id=${idResult.value}`];
  }

  function rollback(params) {
    const keyError = ensureKeys(params, ["steps"]);
    if (keyError) {
      return [keyError];
    }
    const steps = readInt(params, "steps", {
      defaultValue: 1, minimum: 1, maximum: MAX_ENTITIES,
    });
    if (steps.error) {
      return [steps.error];
    }
    const result = journal.rollback(registry, steps.value);
    if (!result.ok) {
      return [result.error];
    }
    return [`OK ROLLBACK steps=${steps.value} remaining=${registry.count()}`];
  }

  return { register, update, remove, rollback };
}

module.exports = { renderEntity, createOperationEngine };
