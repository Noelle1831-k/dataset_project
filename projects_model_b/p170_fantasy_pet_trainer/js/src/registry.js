"use strict";

/** Indexed repository factory with immutable-copy snapshots. */

const { createPet } = require("./domain");

const REGISTRY_CAP = 256;

function createRegistry() {
  const pets = new Map();

  function count() {
    return pets.size;
  }

  function contains(petId) {
    return pets.has(petId);
  }

  function get(petId) {
    return pets.get(petId);
  }

  function add(pet) {
    if (!pet || pets.has(pet.id) || pets.size >= REGISTRY_CAP) return false;
    pets.set(pet.id, pet);
    return true;
  }

  function replace(pet) {
    if (!pet || !pets.has(pet.id)) return false;
    pets.set(pet.id, pet);
    return true;
  }

  function remove(petId) {
    return pets.delete(petId);
  }

  function list() {
    return Array.from(pets.values());
  }

  function totalSum() {
    let total = 0;
    for (const pet of pets.values()) {
      total += pet.total;
    }
    return total;
  }

  function snapshot() {
    const copies = new Map();
    for (const [petId, pet] of pets.entries()) {
      copies.set(petId, createPet(pet.id, pet.species, pet.power, pet.speed, pet.bond));
    }
    return copies;
  }

  function restore(copy) {
    pets.clear();
    for (const [petId, pet] of copy.entries()) {
      pets.set(petId, pet);
    }
  }

  return { count, contains, get, add, replace, remove, list, totalSum, snapshot, restore };
}

module.exports = { REGISTRY_CAP, createRegistry };
