"""NotebookMind indexed repository: record tables, lookups and counters."""
from domain import clone_idea, clone_notebook, clone_page
from lexer import IDEA_CAP, NB_CAP, PAGE_CAP


def err_line(code, detail=None):
    """Render the canonical error line, optionally with a key=value detail."""
    if detail is None:
        return "ERR " + code
    return "ERR " + code + " " + detail


class Registry:
    """Indexed store for notebooks, pages and idea nodes."""

    def __init__(self):
        self.notebooks = {}
        self.pages = {}
        self.ideas = {}
        self.seq = 0

    def capacity_left(self, kind):
        """Remaining slots for one record kind."""
        if kind == "notebook":
            return NB_CAP - len(self.notebooks)
        if kind == "page":
            return PAGE_CAP - len(self.pages)
        return IDEA_CAP - len(self.ideas)

    def notebook(self, nb_id):
        """Notebook lookup by identifier."""
        return self.notebooks.get(nb_id)

    def page(self, page_id):
        """Page lookup by identifier."""
        return self.pages.get(page_id)

    def idea(self, idea_id):
        """Idea lookup by identifier."""
        return self.ideas.get(idea_id)

    def add_notebook(self, nb):
        """Insert a notebook record."""
        self.notebooks[nb.nb_id] = nb

    def add_page(self, page):
        """Insert a page record."""
        self.pages[page.page_id] = page

    def add_idea(self, idea):
        """Insert an idea record and stamp it with the next sequence number."""
        self.seq += 1
        idea.seq = self.seq
        self.ideas[idea.idea_id] = idea

    def pages_of(self, nb_id):
        """All pages of a notebook ordered by display order then id."""
        rows = [p for p in self.pages.values() if p.nb_id == nb_id]
        rows.sort(key=lambda p: (p.order, p.page_id))
        return rows

    def page_ideas(self, page_id):
        """All ideas sitting on one page, oldest first."""
        rows = [i for i in self.ideas.values() if i.page_id == page_id]
        rows.sort(key=lambda i: (i.seq, i.idea_id))
        return rows

    def ideas_of(self, nb_id):
        """All ideas reachable from a notebook, oldest first."""
        page_ids = {p.page_id for p in self.pages_of(nb_id)}
        rows = [i for i in self.ideas.values() if i.page_id in page_ids]
        rows.sort(key=lambda i: (i.seq, i.idea_id))
        return rows

    def remove_idea(self, idea_id):
        """Delete one idea node, returning the number of erased records."""
        self.ideas.pop(idea_id, None)
        return 1

    def remove_page(self, page_id):
        """Delete a page and cascade to every idea drawn on it."""
        victims = self.page_ideas(page_id)
        for idea in victims:
            self.ideas.pop(idea.idea_id, None)
        self.pages.pop(page_id, None)
        return 1 + len(victims)

    def remove_notebook(self, nb_id):
        """Delete a notebook with a full cascade down to idea nodes."""
        total = 0
        for page in self.pages_of(nb_id):
            total += self.remove_page(page.page_id)
        self.notebooks.pop(nb_id, None)
        return total + 1

    def clone(self):
        """Deep copy used for journal snapshots and rollback replay."""
        twin = Registry()
        twin.notebooks = {k: clone_notebook(v) for k, v in self.notebooks.items()}
        twin.pages = {k: clone_page(v) for k, v in self.pages.items()}
        twin.ideas = {k: clone_idea(v) for k, v in self.ideas.items()}
        twin.seq = self.seq
        return twin
