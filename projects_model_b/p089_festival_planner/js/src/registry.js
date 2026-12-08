"use strict";

const { MAX_ARTISTS } = require("./domain");
const { ProtocolError } = require("./lexer");

function createRegistry() {
  return {
    artists: [],
    initialized: false,
    budget: 0,
    capacity: 1,
    weather: 50,
    competition: 50,
    day: 0,
    totalRevenue: 0,
    totalCost: 0,
    lastAttendance: 0,
    lastSatisfaction: 50,
  };
}

function resetRegistry(registry, budget, capacity, weather, competition) {
  registry.artists = [];
  registry.initialized = true;
  registry.budget = budget;
  registry.capacity = capacity;
  registry.weather = weather;
  registry.competition = competition;
  registry.day = 0;
  registry.totalRevenue = 0;
  registry.totalCost = 0;
  registry.lastAttendance = 0;
  registry.lastSatisfaction = 50;
}

function cloneRegistry(registry) {
  const copy = createRegistry();
  copy.artists = registry.artists.map((artist) => ({ ...artist }));
  copy.initialized = registry.initialized;
  copy.budget = registry.budget;
  copy.capacity = registry.capacity;
  copy.weather = registry.weather;
  copy.competition = registry.competition;
  copy.day = registry.day;
  copy.totalRevenue = registry.totalRevenue;
  copy.totalCost = registry.totalCost;
  copy.lastAttendance = registry.lastAttendance;
  copy.lastSatisfaction = registry.lastSatisfaction;
  return copy;
}

function restoreRegistry(registry, snapshot) {
  const fresh = cloneRegistry(snapshot);
  registry.artists = fresh.artists;
  registry.initialized = fresh.initialized;
  registry.budget = fresh.budget;
  registry.capacity = fresh.capacity;
  registry.weather = fresh.weather;
  registry.competition = fresh.competition;
  registry.day = fresh.day;
  registry.totalRevenue = fresh.totalRevenue;
  registry.totalCost = fresh.totalCost;
  registry.lastAttendance = fresh.lastAttendance;
  registry.lastSatisfaction = fresh.lastSatisfaction;
}

function findArtistIndex(registry, id) {
  return registry.artists.findIndex((artist) => artist.id === id);
}

function findArtist(registry, id) {
  const index = findArtistIndex(registry, id);
  return index >= 0 ? registry.artists[index] : undefined;
}

function addArtist(registry, artist) {
  if (registry.artists.length >= MAX_ARTISTS) {
    throw new ProtocolError("LIMIT");
  }
  registry.artists.push(artist);
}

function removeArtist(registry, id) {
  const index = findArtistIndex(registry, id);
  if (index < 0) {
    throw new ProtocolError("NOT_FOUND");
  }
  return registry.artists.splice(index, 1)[0];
}

function activeArtists(registry) {
  return registry.artists.filter((artist) => artist.status === "active");
}

function activeSum(registry, field) {
  return activeArtists(registry).reduce((total, artist) => total + artist[field], 0);
}

function genreCount(registry) {
  return new Set(activeArtists(registry).map((artist) => artist.genre)).size;
}

module.exports = {
  createRegistry, resetRegistry, cloneRegistry, restoreRegistry, findArtistIndex,
  findArtist, addArtist, removeArtist, activeArtists, activeSum, genreCount,
};
