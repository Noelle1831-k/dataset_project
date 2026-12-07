"use strict";

const { NB_CAP, PAGE_CAP, IDEA_CAP } = require("./lexer");
const { cloneNotebook, clonePage, cloneIdea } = require("./domain");

function createRegistry() {
  const notebooks = new Map();
  const pages = new Map();
  const ideas = new Map();
  const registry = {
    notebooks,
    pages,
    ideas,
    seq: 0,

    capacityLeft(kind) {
      if (kind === "notebook") {
        return NB_CAP - notebooks.size;
      }
      if (kind === "page") {
        return PAGE_CAP - pages.size;
      }
      return IDEA_CAP - ideas.size;
    },

    notebook(nbId) {
      return notebooks.get(nbId);
    },

    page(pageId) {
      return pages.get(pageId);
    },

    idea(ideaId) {
      return ideas.get(ideaId);
    },

    addNotebook(nb) {
      notebooks.set(nb.nbId, nb);
    },

    addPage(page) {
      pages.set(page.pageId, page);
    },

    addIdea(idea) {
      registry.seq += 1;
      idea.seq = registry.seq;
      ideas.set(idea.ideaId, idea);
    },

    pagesOf(nbId) {
      const rows = Array.from(pages.values()).filter((page) => page.nbId === nbId);
      rows.sort((left, right) => {
        if (left.order !== right.order) {
          return left.order - right.order;
        }
        return left.pageId < right.pageId ? -1 : left.pageId > right.pageId ? 1 : 0;
      });
      return rows;
    },

    pageIdeas(pageId) {
      const rows = Array.from(ideas.values()).filter((idea) => idea.pageId === pageId);
      rows.sort((left, right) => {
        if (left.seq !== right.seq) {
          return left.seq - right.seq;
        }
        return left.ideaId < right.ideaId ? -1 : left.ideaId > right.ideaId ? 1 : 0;
      });
      return rows;
    },

    ideasOf(nbId) {
      const pageIds = new Set(registry.pagesOf(nbId).map((page) => page.pageId));
      const rows = Array.from(ideas.values()).filter((idea) => pageIds.has(idea.pageId));
      rows.sort((left, right) => {
        if (left.seq !== right.seq) {
          return left.seq - right.seq;
        }
        return left.ideaId < right.ideaId ? -1 : left.ideaId > right.ideaId ? 1 : 0;
      });
      return rows;
    },

    removeIdea(ideaId) {
      ideas.delete(ideaId);
      return 1;
    },

    removePage(pageId) {
      const victims = registry.pageIdeas(pageId);
      for (const idea of victims) {
        ideas.delete(idea.ideaId);
      }
      pages.delete(pageId);
      return 1 + victims.length;
    },

    removeNotebook(nbId) {
      let total = 0;
      for (const page of registry.pagesOf(nbId)) {
        total += registry.removePage(page.pageId);
      }
      notebooks.delete(nbId);
      return total + 1;
    },

    clone() {
      const twin = createRegistry();
      for (const [key, value] of notebooks) {
        twin.notebooks.set(key, cloneNotebook(value));
      }
      for (const [key, value] of pages) {
        twin.pages.set(key, clonePage(value));
      }
      for (const [key, value] of ideas) {
        twin.ideas.set(key, cloneIdea(value));
      }
      twin.seq = registry.seq;
      return twin;
    },
  };
  return registry;
}

module.exports = { createRegistry };
