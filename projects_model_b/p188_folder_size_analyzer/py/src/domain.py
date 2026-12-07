"""Folder entities, policy constants, and linkage invariants."""
from dataclasses import dataclass

ALERT_BYTES = 1_048_576
ROOT = "ROOT"
MAX_DEPTH = 32


@dataclass
class Folder:
    """A tracked directory with aggregate byte and file counts."""
    fid: str
    parent: str
    size: int
    files: int


def make_folder(fid, parent, size, files):
    """Build a normalized folder entity."""
    return Folder(fid=fid, parent=parent, size=size, files=files)


def parent_label(parent):
    """Render an empty internal parent marker as ROOT."""
    return parent if parent else ROOT


def is_alerting(folder):
    """Policy threshold used by REPORT's big-folder counter."""
    return folder.size >= ALERT_BYTES


def check_linkage(lookup, fid, parent):
    """Reject unknown parents, self-parenting, and cyclic chains."""
    if parent == ROOT:
        return None
    if parent == fid:
        return "ERR CYCLE"
    if lookup(parent) is None:
        return "ERR NOT_FOUND"
    node = parent
    hops = 0
    while node != ROOT:
        entry = lookup(node)
        if entry is None:
            return None
        if entry.parent == fid:
            return "ERR CYCLE"
        node = entry.parent
        hops += 1
        if hops > MAX_DEPTH:
            return "ERR CYCLE"
    return None


def depth_of(lookup, parent):
    """Return the number of ancestor links above parent."""
    depth = 0
    node = parent
    while node != ROOT and node:
        entry = lookup(node)
        if entry is None:
            break
        depth += 1
        node = entry.parent
        if depth > MAX_DEPTH:
            break
    return depth
