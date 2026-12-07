"use strict";

function cloneParties(parties) {
  const copy = {};
  for (const partyId of Object.keys(parties)) {
    const party = parties[partyId];
    copy[partyId] = {
      partyId: party.partyId,
      members: party.members.slice(),
      formedStep: party.formedStep,
    };
  }
  return copy;
}

function cloneRegistryState(heroes) {
  const copy = {};
  for (const heroId of Object.keys(heroes)) {
    const hero = heroes[heroId];
    copy[heroId] = {
      heroId: hero.heroId,
      role: hero.role,
      power: hero.power,
      synergy: hero.synergy,
      registeredStep: hero.registeredStep,
    };
  }
  return copy;
}

function createJournal() {
  const entries = [];

  function record(registry, parties, label) {
    const step = entries.length === 0 ? 0 : entries[entries.length - 1].step + 1;
    entries.push({
      step,
      label,
      registry: registry.snapshot(),
      parties: cloneParties(parties),
    });
    return step;
  }

  function restore(step) {
    const index = entries.findIndex((entry) => entry.step === step);
    if (index < 0) {
      return null;
    }
    const entry = entries[index];
    entries.splice(index + 1);
    return {
      registry: cloneRegistryState(entry.registry),
      parties: cloneParties(entry.parties),
    };
  }

  function currentStep() {
    return entries.length === 0 ? 0 : entries[entries.length - 1].step;
  }

  function size() {
    return entries.length;
  }

  return { record, restore, currentStep, size };
}

module.exports = { createJournal, cloneParties };
