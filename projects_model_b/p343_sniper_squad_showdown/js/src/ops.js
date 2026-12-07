"use strict";

const domain = require("./domain");

function fail(code) {
  return { ok: false, err: code };
}

function createEngine(registry) {
  function enlist(operative) {
    if (registry.insert(operative) === false) {
      return fail("DUP_ID");
    }
    return { ok: true, oid: operative.oid };
  }

  function reload(operative, updates) {
    if (operative === null) {
      return fail("NOT_FOUND");
    }
    if (domain.isReady(operative) === false) {
      return fail("LOCKED");
    }
    if (updates.rifle !== undefined) {
      operative.rifle = updates.rifle;
    }
    if (updates.skill !== undefined) {
      operative.skill = updates.skill;
    }
    if (updates.stealth !== undefined) {
      operative.stealth = updates.stealth;
    }
    if (updates.range !== undefined) {
      operative.range = updates.range;
    }
    return { ok: true, oid: operative.oid };
  }

  function engage(operative, distance) {
    if (operative === null) {
      return fail("NOT_FOUND");
    }
    if (domain.isKia(operative)) {
      return fail("KIA");
    }
    const hit = domain.engagementIsHit(
      operative.skill, operative.stealth, operative.range, distance);
    let points = 0;
    operative.shots += 1;
    if (hit) {
      points = domain.computePoints(
        operative.skill, operative.range, operative.rifle);
      operative.hits += 1;
      operative.score += points;
    }
    operative.status = domain.STATUS_DEPLOYED;
    return {
      ok: true,
      oid: operative.oid,
      hit: hit ? 1 : 0,
      points: points,
      total: operative.score,
    };
  }

  function standdown(operative) {
    if (operative === null) {
      return fail("NOT_FOUND");
    }
    if (operative.status !== domain.STATUS_DEPLOYED) {
      return fail("NOT_DEPLOYED");
    }
    operative.status = domain.STATUS_READY;
    return {
      ok: true,
      oid: operative.oid,
      shots: operative.shots,
      hits: operative.hits,
    };
  }

  return { enlist, reload, engage, standdown };
}

module.exports = { createEngine };
