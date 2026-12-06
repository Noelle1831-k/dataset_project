"""Create, update, attach-quiz and remove state transitions."""

from parser import MAX_SCENES, parse_int, valid_character, valid_id, valid_theme, valid_title
from store import drop_scene, get_scene, get_story, insert_scene, insert_story, new_scene, new_story, scene_count


def create_story(state, history, args):
    if len(args) != 4:
        return "ERR ARG"
    story_id, title, low_tok, high_tok = args
    if not valid_id(story_id) or not valid_title(title):
        return "ERR ARG"
    low = parse_int(low_tok, 0, 12)
    high = parse_int(high_tok, 0, 12)
    if low is None or high is None or low > high:
        return "ERR ARG"
    if get_story(state, story_id) is not None:
        return "ERR DUP"
    history.push(state)
    insert_story(state, new_story(story_id, title, low, high))
    return "OK CREATE " + story_id


def add_scene(state, history, args):
    if len(args) != 5:
        return "ERR ARG"
    story_id, scene_id, theme, character, words_tok = args
    if not valid_id(story_id) or not valid_id(scene_id):
        return "ERR ARG"
    if not valid_theme(theme) or not valid_character(character):
        return "ERR ARG"
    words = parse_int(words_tok, 1, 5000)
    if words is None:
        return "ERR ARG"
    story = get_story(state, story_id)
    if story is None:
        return "ERR NOENT"
    if get_scene(story, scene_id) is not None:
        return "ERR DUP"
    if scene_count(story) >= MAX_SCENES:
        return "ERR CAP"
    history.push(state)
    insert_scene(story, new_scene(scene_id, theme, character, words))
    return "OK ADD " + story_id + " " + scene_id


def edit_scene(state, history, args):
    if len(args) != 3:
        return "ERR ARG"
    story_id, scene_id, words_tok = args
    if not valid_id(story_id) or not valid_id(scene_id):
        return "ERR ARG"
    words = parse_int(words_tok, 1, 5000)
    if words is None:
        return "ERR ARG"
    story = get_story(state, story_id)
    if story is None:
        return "ERR NOENT"
    scene = get_scene(story, scene_id)
    if scene is None:
        return "ERR NOENT"
    history.push(state)
    scene["words"] = words
    return "OK EDIT " + story_id + " " + scene_id + " " + str(words)


def attach_quiz(state, history, args):
    if len(args) != 4:
        return "ERR ARG"
    story_id, scene_id, q_tok, d_tok = args
    if not valid_id(story_id) or not valid_id(scene_id):
        return "ERR ARG"
    qcount = parse_int(q_tok, 1, 10)
    difficulty = parse_int(d_tok, 1, 5)
    if qcount is None or difficulty is None:
        return "ERR ARG"
    story = get_story(state, story_id)
    if story is None:
        return "ERR NOENT"
    scene = get_scene(story, scene_id)
    if scene is None:
        return "ERR NOENT"
    if scene["words"] < 100:
        return "ERR RULE"
    history.push(state)
    scene["qcount"] = qcount
    scene["difficulty"] = difficulty
    return "OK QUIZ " + story_id + " " + scene_id + " " + str(qcount) + " " + str(difficulty)


def remove_scene(state, history, args):
    if len(args) != 2:
        return "ERR ARG"
    story_id, scene_id = args
    if not valid_id(story_id) or not valid_id(scene_id):
        return "ERR ARG"
    story = get_story(state, story_id)
    if story is None:
        return "ERR NOENT"
    if get_scene(story, scene_id) is None:
        return "ERR NOENT"
    history.push(state)
    drop_scene(story, scene_id)
    return "OK REMOVE " + story_id + " " + scene_id
