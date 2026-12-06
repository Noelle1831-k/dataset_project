"""In-memory story and scene containers with index helpers."""

from parser import MAX_SCENES


def init_state():
    return {"stories": {}, "counter": 0}


def new_story(story_id, title, age_min, age_max):
    return {
        "id": story_id,
        "title": title,
        "age_min": age_min,
        "age_max": age_max,
        "scenes": {},
    }


def new_scene(scene_id, theme, character, words):
    return {
        "id": scene_id,
        "theme": theme,
        "character": character,
        "words": words,
        "qcount": 0,
        "difficulty": 0,
    }


def get_story(state, story_id):
    return state["stories"].get(story_id)


def get_scene(story, scene_id):
    return story["scenes"].get(scene_id)


def scene_count(story):
    return len(story["scenes"])


def scene_capacity(story):
    return MAX_SCENES - len(story["scenes"])


def scene_list(story):
    return list(story["scenes"].values())


def all_stories(state):
    return list(state["stories"].values())


def insert_story(state, story):
    state["stories"][story["id"]] = story


def insert_scene(story, scene):
    story["scenes"][scene["id"]] = scene


def drop_scene(story, scene_id):
    if scene_id in story["scenes"]:
        del story["scenes"][scene_id]
