"use strict";

// Indexed player/listing repositories with aggregate board counters.
function createRegistry() {
  let players = Object.create(null);
  let listings = Object.create(null);
  const counter = { posted: 0, removed: 0, trades: 0, gmv: 0, fees: 0 };

  function player(pid) {
    return players[pid];
  }

  function listing(lid) {
    return listings[lid];
  }

  function addPlayer(entity) {
    players[entity.id] = entity;
  }

  function addListing(entity) {
    listings[entity.id] = entity;
    counter.posted += 1;
  }

  function dropListing(lid) {
    if (lid in listings) {
      delete listings[lid];
      return true;
    }
    return false;
  }

  function playerCount() {
    return Object.keys(players).length;
  }

  function listingCount() {
    return Object.keys(listings).length;
  }

  function listingsKeys() {
    return Object.keys(listings);
  }

  function snapshot() {
    const playerCopy = Object.create(null);
    Object.keys(players).forEach((pid) => {
      playerCopy[pid] = Object.assign({}, players[pid]);
    });
    const listingCopy = Object.create(null);
    Object.keys(listings).forEach((lid) => {
      listingCopy[lid] = Object.assign({}, listings[lid]);
    });
    return {
      players: playerCopy,
      listings: listingCopy,
      counter: Object.assign({}, counter),
    };
  }

  function restore(snap) {
    players = snap.players;
    listings = snap.listings;
    Object.keys(counter).forEach((key) => {
      counter[key] = snap.counter[key];
    });
  }

  function meanBps(pid) {
    const entity = players[pid];
    if (!entity || entity.rating_count <= 0) {
      return 0;
    }
    return Math.floor((entity.rating_sum * 10000) / entity.rating_count);
  }

  return {
    player, listing, addPlayer, addListing, dropListing, playerCount,
    listingCount, listingsKeys, snapshot, restore, meanBps, counter,
  };
}

module.exports = { createRegistry };
