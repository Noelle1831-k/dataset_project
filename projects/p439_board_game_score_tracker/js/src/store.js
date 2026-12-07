"use strict";

function Player(name) {
  this.name = name;
  this.total = 0;
  this.plays = 0;
  this.best = 0;
  this.last = 0;
}

function State() {
  this.game = "";
  this.players = [];
  this.index = Object.create(null);
  this.initialized = false;
  this.ruleEnabled = false;
  this.threshold = 0;
  this.bonus = 0;
  this.turn = 0;
  this.history = [];
}

function resetState(state, game, names) {
  state.game = game;
  state.players = [];
  state.index = Object.create(null);
  for (let position = 0; position < names.length; position += 1) {
    const player = new Player(names[position]);
    state.players.push(player);
    state.index[player.name] = position;
  }
  state.initialized = true;
  state.ruleEnabled = false;
  state.threshold = 0;
  state.bonus = 0;
  state.turn = 0;
  state.history = [];
}

function findPlayer(state, name) {
  if (!(name in state.index)) {
    return -1;
  }
  return state.index[name];
}

function totalScore(state) {
  let total = 0;
  for (let index = 0; index < state.players.length; index += 1) {
    total += state.players[index].total;
  }
  return total;
}

module.exports = { Player, State, resetState, findPlayer, totalScore };
