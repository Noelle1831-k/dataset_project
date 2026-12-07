"use strict";

const MAX_PETS = 100;
const MAX_HISTORY = 100;

class Pet {
  constructor(petId, species, power, speed, wisdom) {
    this.petId = petId;
    this.species = species;
    this.power = power;
    this.speed = speed;
    this.wisdom = wisdom;
    this.fly = 0;
    this.race = 0;
    this.battle = 0;
    this.energy = 100;
    this.wins = 0;
    this.losses = 0;
  }

  state() {
    return {
      petId: this.petId, species: this.species, power: this.power,
      speed: this.speed, wisdom: this.wisdom, fly: this.fly,
      race: this.race, battle: this.battle, energy: this.energy,
      wins: this.wins, losses: this.losses,
    };
  }
}

class Game {
  constructor() {
    this.pets = new Map();
    this.history = [];
  }

  size() {
    return this.pets.size;
  }

  hasRoom() {
    return this.pets.size < MAX_PETS;
  }

  find(petId) {
    return this.pets.get(petId);
  }

  insert(pet) {
    this.pets.set(pet.petId, pet);
  }

  allPets() {
    return Array.from(this.pets.values());
  }

  snapshot() {
    const saved = [];
    for (const pet of this.pets.values()) {
      saved.push(pet.state());
    }
    return saved;
  }

  restore(snapshot) {
    this.pets = new Map();
    for (const saved of snapshot) {
      const pet = new Pet(saved.petId, saved.species, saved.power,
        saved.speed, saved.wisdom);
      pet.fly = saved.fly;
      pet.race = saved.race;
      pet.battle = saved.battle;
      pet.energy = saved.energy;
      pet.wins = saved.wins;
      pet.losses = saved.losses;
      this.pets.set(pet.petId, pet);
    }
  }
}

module.exports = { MAX_PETS, MAX_HISTORY, Pet, Game };
