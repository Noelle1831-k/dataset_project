"use strict";

const {
  ACUITY_MIN, ACUITY_MAX, WEIGHT_MIN, WEIGHT_MAX, MAX_RECORDS,
} = require("./domain");
const { ID_RE, NAME_RE, decodeBound, decodeFields, decodeSymptoms } = require("./lexer");
const { createCondition, conditionRisk, conditionBand } = require("./domain");

function createOperations(registry, journal) {
  function register(args) {
    if (args.length !== 5) return ["ERR SYNTAX"];
    const cid = args[0];
    const name = args[1];
    if (!ID_RE.test(cid) || !NAME_RE.test(name)) return ["ERR SYNTAX"];
    const acuity = decodeBound(args[2], ACUITY_MIN, ACUITY_MAX);
    const weight = decodeBound(args[3], WEIGHT_MIN, WEIGHT_MAX);
    if (acuity === null || weight === null) return ["ERR VALUE"];
    const symptoms = decodeSymptoms(args[4]);
    if (symptoms === null) return ["ERR SYNTAX"];
    if (registry.get(cid) !== null) return ["ERR DUPLICATE"];
    if (registry.count() >= MAX_RECORDS) return ["ERR LIMIT"];
    const cond = createCondition(cid, name, acuity, weight, symptoms);
    journal.record(registry);
    registry.add(cond);
    const risk = conditionRisk(cond);
    const lines = [
      `REGISTERED id=${cid} name=${name} acuity=${acuity} weight=${weight} `
      + `syms=${cond.symptoms.length} risk=${risk} band=${conditionBand(cond)}`,
    ];
    if (acuity >= 85) lines.push(`ALERT id=${cid} acuity=${acuity} risk=${risk}`);
    return lines;
  }

  function update(args) {
    if (args.length < 2) return ["ERR SYNTAX"];
    const cid = args[0];
    if (!ID_RE.test(cid)) return ["ERR SYNTAX"];
    const current = registry.get(cid);
    if (current === null) return ["ERR NOT_FOUND"];
    const decoded = decodeFields(args.slice(1));
    if (decoded.error !== null) return [`ERR ${decoded.error}`];
    let acuity = current.acuity;
    let weight = current.weight;
    let symptoms = current.symptoms.slice();
    for (const [key, raw] of decoded.fields) {
      if (key === "acuity") {
        const value = decodeBound(raw, ACUITY_MIN, ACUITY_MAX);
        if (value === null) return ["ERR VALUE"];
        acuity = value;
      } else if (key === "weight") {
        const value = decodeBound(raw, WEIGHT_MIN, WEIGHT_MAX);
        if (value === null) return ["ERR VALUE"];
        weight = value;
      } else {
        const list = decodeSymptoms(raw);
        if (list === null) return ["ERR SYNTAX"];
        symptoms = list;
      }
    }
    const updated = createCondition(cid, current.name, acuity, weight, symptoms);
    const previousAcuity = current.acuity;
    journal.record(registry);
    registry.replace(updated);
    const risk = conditionRisk(updated);
    const lines = [
      `UPDATED id=${cid} acuity=${acuity} weight=${weight} `
      + `syms=${updated.symptoms.length} risk=${risk} band=${conditionBand(updated)}`,
    ];
    if (acuity >= 85 && previousAcuity < 85) {
      lines.push(`ALERT id=${cid} acuity=${acuity} risk=${risk}`);
    }
    return lines;
  }

  function remove(args) {
    if (args.length !== 1) return ["ERR SYNTAX"];
    const cid = args[0];
    if (!ID_RE.test(cid)) return ["ERR SYNTAX"];
    if (registry.get(cid) === null) return ["ERR NOT_FOUND"];
    journal.record(registry);
    registry.remove(cid);
    return [`REMOVED id=${cid} count=${registry.count()}`];
  }

  function rollback(args) {
    if (args.length !== 1) return ["ERR SYNTAX"];
    const steps = decodeBound(args[0], 1, 1000);
    if (steps === null) return ["ERR VALUE"];
    if (journal.depth() === 0) return ["ERR EMPTY"];
    const applied = journal.rollback(registry, steps);
    return [`ROLLBACK applied=${applied} count=${steps} seq=${journal.depth()}`];
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
