"use strict";

// Indexed repository for cars, tracks and lap attempts.
const { snapshot } = require("./domain");

function createRegistry() {
  const cars = {};
  const tracks = {};
  let laps = [];
  const carLaps = {};
  const trackLaps = {};

  function hasCar(ident) {
    return Object.prototype.hasOwnProperty.call(cars, ident);
  }

  function hasTrack(ident) {
    return Object.prototype.hasOwnProperty.call(tracks, ident);
  }

  function addCar(car) {
    cars[car.ident] = car;
    if (!Object.prototype.hasOwnProperty.call(carLaps, car.ident)) {
      carLaps[car.ident] = [];
    }
  }

  function addTrack(track) {
    tracks[track.ident] = track;
    if (!Object.prototype.hasOwnProperty.call(trackLaps, track.ident)) {
      trackLaps[track.ident] = [];
    }
  }

  function addLap(lap) {
    laps.push(lap);
    if (!Object.prototype.hasOwnProperty.call(carLaps, lap.car)) {
      carLaps[lap.car] = [];
    }
    carLaps[lap.car].push(lap);
    if (!Object.prototype.hasOwnProperty.call(trackLaps, lap.track)) {
      trackLaps[lap.track] = [];
    }
    trackLaps[lap.track].push(lap);
  }

  function getCar(ident) {
    return hasCar(ident) ? cars[ident] : undefined;
  }

  function getTrack(ident) {
    return hasTrack(ident) ? tracks[ident] : undefined;
  }

  function lapsOfCar(ident) {
    return Object.prototype.hasOwnProperty.call(carLaps, ident) ? carLaps[ident] : [];
  }

  function allLaps() {
    return laps;
  }

  function lapsOnTrack(ident) {
    return Object.prototype.hasOwnProperty.call(trackLaps, ident) ? trackLaps[ident] : [];
  }

  function counts() {
    let clean = 0;
    for (let index = 0; index < laps.length; index += 1) {
      if (laps[index].clean === 1) {
        clean += 1;
      }
    }
    return { cars: Object.keys(cars).length, tracks: Object.keys(tracks).length, laps: laps.length, clean };
  }

  function state() {
    return snapshot(cars, tracks, laps);
  }

  function restore(saved) {
    const key = Object.keys(cars);
    for (let index = 0; index < key.length; index += 1) {
      delete cars[key[index]];
    }
    const trackKey = Object.keys(tracks);
    for (let index = 0; index < trackKey.length; index += 1) {
      delete tracks[trackKey[index]];
    }
    const carBucket = Object.keys(carLaps);
    for (let index = 0; index < carBucket.length; index += 1) {
      delete carLaps[carBucket[index]];
    }
    const trackBucket = Object.keys(trackLaps);
    for (let index = 0; index < trackBucket.length; index += 1) {
      delete trackLaps[trackBucket[index]];
    }
    laps = [];
    const carIds = Object.keys(saved.cars);
    for (let index = 0; index < carIds.length; index += 1) {
      cars[carIds[index]] = saved.cars[carIds[index]];
      carLaps[carIds[index]] = [];
    }
    const trackIds = Object.keys(saved.tracks);
    for (let index = 0; index < trackIds.length; index += 1) {
      tracks[trackIds[index]] = saved.tracks[trackIds[index]];
      trackLaps[trackIds[index]] = [];
    }
    for (let index = 0; index < saved.laps.length; index += 1) {
      addLap(saved.laps[index]);
    }
  }

  return { hasCar, hasTrack, addCar, addTrack, addLap, getCar, getTrack, lapsOfCar, lapsOnTrack, allLaps, counts, state, restore };
}

module.exports = { createRegistry };
