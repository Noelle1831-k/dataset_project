"use strict";

const fs = require("fs");
const { TERRAINS, STATUS_NEUTRAL, STATUS_HELD } = require("./domain");
const { parseRequest, parseInteger, parseIdentifier, unknownKeys, missingKeys } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperations } = require("./ops");
const { filterProvinces, collectRankings, applyTop } = require("./search");
const { summarizeScores, renderProvince, renderRank, reportHeader } = require("./metrics");

function runStream(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const output = [];
  const emit = (line) => { output.push(line); };

  function handleRollback(request) {
    if (unknownKeys(request.pairs, new Set(["steps"])) || missingKeys(request.pairs, new Set(["steps"]))) {
      emit("ERR ARG");
      return;
    }
    const decoded = parseInteger(request.pairs.steps, 1, 12);
    if (decoded.error) {
      emit(decoded.error);
      return;
    }
    const outcome = journal.rollback(registry, decoded.value);
    if (outcome.error) emit(outcome.error);
    else emit(`OK ROLLBACK steps=${decoded.value} entries=${outcome.depth} turn=${registry.turn}`);
  }

  function decodeFilters(pairs) {
    if (unknownKeys(pairs, new Set(["owner", "terrain", "status", "min_garrison"]))) {
      return { filters: null, error: "ERR ARG" };
    }
    const filters = {};
    if (pairs.owner !== undefined) {
      const owner = parseIdentifier(pairs.owner);
      if (owner.error) return { filters: null, error: owner.error };
      filters.owner = owner.value;
    }
    if (pairs.terrain !== undefined) {
      if (!TERRAINS.includes(pairs.terrain)) return { filters: null, error: "ERR ARG" };
      filters.terrain = pairs.terrain;
    }
    if (pairs.status !== undefined) {
      if (pairs.status !== STATUS_NEUTRAL && pairs.status !== STATUS_HELD) {
        return { filters: null, error: "ERR ARG" };
      }
      filters.status = pairs.status;
    }
    if (pairs.min_garrison !== undefined) {
      const minimum = parseInteger(pairs.min_garrison, 0, 999);
      if (minimum.error) return { filters: null, error: minimum.error };
      filters.minGarrison = minimum.value;
    }
    return { filters, error: null };
  }

  function dispatch(request) {
    if (request.error !== null) { emit(request.error); return false; }
    if (request.verb === "") return false;
    if (request.verb === "EXIT" || request.verb === "QUIT") {
      if (Object.keys(request.pairs).length > 0) { emit("ERR ARG"); return false; }
      return true;
    }
    if (request.verb === "INIT") {
      if (unknownKeys(request.pairs, new Set(["provinces"])) || missingKeys(request.pairs, new Set(["provinces"]))) {
        emit("ERR ARG");
        return false;
      }
      const outcome = operations.initialize(request.pairs.provinces);
      if (outcome.error) emit(outcome.error);
      else emit(`OK INIT provinces=${outcome.payload.provinces} turn=${outcome.payload.turn}`);
      return false;
    }
    if (request.verb === "REGISTER") {
      if (unknownKeys(request.pairs, new Set(["army", "owner", "strength"])) ||
          missingKeys(request.pairs, new Set(["army", "owner", "strength"]))) {
        emit("ERR ARG");
        return false;
      }
      const outcome = operations.register(request.pairs.army, request.pairs.owner, request.pairs.strength);
      if (outcome.error) emit(outcome.error);
      else {
        const army = outcome.payload.army;
        emit(`OK REGISTER army=${army.aid} owner=${army.owner} strength=${army.strength} turn=${outcome.payload.turn}`);
      }
      return false;
    }
    if (request.verb === "ACT") {
      if (unknownKeys(request.pairs, new Set(["army", "target"])) ||
          missingKeys(request.pairs, new Set(["army", "target"]))) {
        emit("ERR ARG");
        return false;
      }
      const outcome = operations.act(request.pairs.army, request.pairs.target);
      if (outcome.error) emit(outcome.error);
      else {
        const value = outcome.payload;
        emit(`OK ACT army=${value.army.aid} target=${value.province.pid} result=${value.result} ` +
          `owner=${value.province.owner} garrison=${value.province.garrison} ` +
          `strength=${value.strength} turn=${value.turn}`);
      }
      return false;
    }
    if (request.verb === "ROLLBACK") { handleRollback(request); return false; }
    if (request.verb === "FILTER") {
      if (!registry.initialized) { emit("ERR STATE"); return false; }
      const decoded = decodeFilters(request.pairs);
      if (decoded.error) { emit(decoded.error); return false; }
      const selected = filterProvinces(registry, decoded.filters);
      emit(`OK FILTER count=${selected.length}`);
      selected.forEach((province) => emit(renderProvince(province)));
      return false;
    }
    if (request.verb === "REPORT") {
      if (!registry.initialized) { emit("ERR STATE"); return false; }
      if (unknownKeys(request.pairs, new Set(["top"]))) { emit("ERR ARG"); return false; }
      const top = parseInteger(request.pairs.top === undefined ? "0" : request.pairs.top, 0, 12);
      if (top.error) { emit(top.error); return false; }
      const rankings = collectRankings(registry);
      const summary = summarizeScores(rankings.map((row) => row.score));
      emit(reportHeader(registry.totals(), rankings.length, summary));
      applyTop(rankings, top.value).forEach((row, index) => emit(renderRank(index + 1, row)));
      return false;
    }
    emit("ERR CMD");
    return false;
  }

  const lines = input.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    if (dispatch(parseRequest(lines[index]))) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

runStream(fs.readFileSync(0, "utf8"));
