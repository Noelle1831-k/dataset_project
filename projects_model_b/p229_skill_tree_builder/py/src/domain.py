"""Domain entities, status vocabulary, and integer scoring rules."""

from dataclasses import dataclass


STATUS_MAXED = "maxed"
STATUS_LEARNED = "learned"
STATUS_LOCKED = "locked"
STATUS_AVAILABLE = "available"
STATUS_ALL = "all"


@dataclass
class SkillNode:
    """A skill definition plus its current allocated rank count."""

    skill_id: str
    tier: int
    cost: int
    max_rank: int
    prereq: str | None = None
    ranks: int = 0


def make_node(skill_id, tier, cost, max_rank, prereq):
    """Build a node after the lexer has checked token shapes."""
    return SkillNode(skill_id, tier, cost, max_rank, prereq, 0)


def score_of(node):
    """Return a stable integer power score for leaderboard ordering."""
    return node.ranks * node.tier * 100 + node.cost * 10 + node.max_rank


def status_of(node, prereq):
    """Classify a node into one disjoint state from its current ranks."""
    if node.ranks >= node.max_rank:
        return STATUS_MAXED
    if node.ranks > 0:
        return STATUS_LEARNED
    if node.prereq is not None and (prereq is None or prereq.ranks < prereq.max_rank):
        return STATUS_LOCKED
    return STATUS_AVAILABLE


def need_ranks(node, prereq):
    """Return how many prerequisite ranks are still outstanding."""
    if node.prereq is None or prereq is None:
        return 0
    missing = prereq.max_rank - prereq.ranks
    return missing if missing > 0 else 0


def prerequisite_ready(node, prereq):
    """Check whether all prerequisite ranks are present."""
    if node.prereq is None:
        return True
    return prereq is not None and prereq.ranks >= prereq.max_rank
