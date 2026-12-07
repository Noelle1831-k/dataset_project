"""NotebookMind domain entities, palette constants and invariant checks."""
from dataclasses import dataclass, replace

TOOLS = ("mind", "flow", "diagram")
COLORS = ("red", "orange", "amber", "green", "teal", "blue", "indigo", "violet", "gray")
WEIGHT_MIN = 0
WEIGHT_MAX = 1000
ORDER_MIN = 0
ORDER_MAX = 999
OUTLIER_BAND = 150


@dataclass
class Notebook:
    """A colour-coded notebook holding an ordered set of pages."""
    nb_id: str
    title: str
    color: str


@dataclass
class Page:
    """One brainstorming canvas bound to a notebook and a display order."""
    page_id: str
    nb_id: str
    order: int
    title: str


@dataclass
class Idea:
    """A weighted idea node drawn with one brainstorming tool."""
    idea_id: str
    page_id: str
    tool: str
    weight: int
    label: str
    color: str
    seq: int


def tool_valid(tool):
    """True when the token names a supported brainstorming tool."""
    return tool in TOOLS


def color_valid(color):
    """True when the token names a palette slot."""
    return color in COLORS


def idea_valid(idea):
    """Check the numeric invariants of a freshly built idea node."""
    if not tool_valid(idea.tool) or not color_valid(idea.color):
        return False
    if not WEIGHT_MIN <= idea.weight <= WEIGHT_MAX:
        return False
    return idea.seq >= 1


def page_valid(page):
    """Check the ordering invariant of a page record."""
    return ORDER_MIN <= page.order <= ORDER_MAX


def clone_notebook(nb):
    """Detached copy used by journal snapshots."""
    return Notebook(nb.nb_id, nb.title, nb.color)


def clone_page(page):
    """Detached copy used by journal snapshots."""
    return Page(page.page_id, page.nb_id, page.order, page.title)


def clone_idea(idea):
    """Detached copy used by journal snapshots."""
    return Idea(idea.idea_id, idea.page_id, idea.tool, idea.weight, idea.label, idea.color, idea.seq)


def with_updates(idea, changes):
    """Return a new idea with only the supplied fields replaced."""
    merged = {
        "tool": idea.tool,
        "weight": idea.weight,
        "label": idea.label,
        "color": idea.color,
    }
    merged.update(changes)
    return replace(idea, tool=merged["tool"], weight=merged["weight"],
                   label=merged["label"], color=merged["color"])
