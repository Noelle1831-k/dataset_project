"""Statistical rollups and canonical output formatters."""
from domain import THEMES


def mean_floor(total, count):
    return 0 if count == 0 else total // count


def median_pages(pages):
    if not pages:
        return 0
    ordered = sorted(pages)
    return ordered[(len(ordered) - 1) // 2]


def p90_pages(pages):
    if not pages:
        return 0
    ordered = sorted(pages)
    return ordered[(len(ordered) - 1) * 90 // 100]


def top_theme(stories):
    counts = {theme: 0 for theme in THEMES}
    for story in stories:
        counts[story.theme] += 1
    if not stories:
        return "-"
    return min(THEMES, key=lambda theme: (-counts[theme], theme))


def format_story(story, prefix="STORY"):
    return (f"{prefix} id={story.story_id} title={story.title} theme={story.theme} "
            f"pages={story.pages} min_age={story.min_age} max_age={story.max_age} "
            f"status={story.status} score={story.score()} ratings={story.rating_count}")


def format_rank(position, story):
    return (f"RANK pos={position} id={story.story_id} "
            f"score={story.score()} ratings={story.rating_count}")


def build_report(stories):
    """Render exact integer aggregate statistics (empty values are zero)."""
    pages = [story.pages for story in stories]
    statuses = {"archived": 0, "draft": 0, "published": 0}
    stars = 0
    ratings = 0
    for story in stories:
        statuses[story.status] += 1
        stars += story.rating_total
        ratings += story.rating_count
    rating_mean = 0 if ratings == 0 else stars * 10000 // ratings
    return (f"REPORT active={len(stories)} draft={statuses['draft']} "
            f"published={statuses['published']} archived={statuses['archived']} "
            f"rated={sum(1 for s in stories if s.rating_count > 0)} "
            f"pages_total={sum(pages)} pages_mean={mean_floor(sum(pages), len(pages))} "
            f"pages_median={median_pages(pages)} pages_p90={p90_pages(pages)} "
            f"rating_mean={rating_mean} top_theme={top_theme(stories)}")
