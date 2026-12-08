"use strict";

const domain = require("./domain");

function createRegistry() {
  return {
    campaign: null,
    entities: new Map(),
    order: [],

    bind(campaign) {
      this.campaign = campaign;
    },

    ready() {
      return this.campaign !== null && this.campaign !== undefined && this.campaign.initialized === true;
    },

    add(vig) {
      if (this.entities.has(vig.vid)) {
        return false;
      }
      this.entities.set(vig.vid, vig);
      this.order.push(vig.vid);
      return true;
    },

    has(vid) {
      return this.entities.has(vid);
    },

    get(vid) {
      return this.entities.get(vid);
    },

    all() {
      return this.order.map((vid) => this.entities.get(vid));
    },

    count() {
      return this.order.length;
    },

    totalScore() {
      return this.all().reduce((total, vig) => total + vig.score, 0);
    },

    totalCaptures() {
      return this.all().reduce((total, vig) => total + vig.captures, 0);
    },

    totalHeat() {
      return this.all().reduce((total, vig) => total + vig.heat, 0);
    },

    snapshot() {
      let camp = null;
      if (this.campaign !== null && this.campaign !== undefined) {
        camp = domain.createCampaign(this.campaign.districts, this.campaign.budget);
        camp.turn = this.campaign.turn;
        camp.initialized = this.campaign.initialized;
      }
      const copies = new Map();
      this.all().forEach((vig) => {
        const copy = domain.createVigilante(vig.vid, vig.skill, vig.stealth);
        copy.weapon = vig.weapon;
        copy.score = vig.score;
        copy.captures = vig.captures;
        copy.deployments = vig.deployments;
        copy.heat = vig.heat;
        copies.set(vig.vid, copy);
      });
      return { campaign: camp, entities: copies, order: this.order.slice() };
    },

    restore(snap) {
      this.campaign = snap.campaign;
      this.entities = snap.entities;
      this.order = snap.order;
    }
  };
}

module.exports = { createRegistry };
