"""State transitions: setup, add, translate, retime and delete."""

import parser
import store
import history

LEXICONS = {
    "en": ("the", "and", "is", "to", "of", "you", "we", "this", "that", "with", "for", "from"),
    "es": ("el", "y", "es", "a", "de", "tu", "nos", "este", "ese", "con", "para", "desde"),
    "fr": ("le", "et", "est", "a", "de", "tu", "nous", "ce", "cette", "avec", "pour", "depuis"),
    "de": ("der", "und", "ist", "zu", "von", "du", "wir", "dies", "das", "mit", "fur", "aus"),
}
HASH_MOD = 1000009
HASH_SEED = 7
LEX_SIZE = 12


def err(code):
    return ["ERR " + code]


def hash_word(word):
    acc = HASH_SEED
    for ch in word:
        acc = (acc * 31 + ord(ch)) % HASH_MOD
    return acc


def translate_word(word, lex):
    acc = hash_word(word)
    slot = (acc + len(word)) % LEX_SIZE
    return lex[slot]


def translate_text(text, dst):
    lex = LEXICONS[dst]
    out = []
    for word in text.split(" "):
        out.append(translate_word(word, lex))
    return " ".join(out)


def do_setup(state, args):
    if len(args) != 4:
        return err("ARGC")
    vid, src, dst, dur_token = args
    if not parser.valid_id(vid):
        return err("BAD_ID")
    if not parser.valid_lang(src) or not parser.valid_lang(dst):
        return err("LANG")
    dur = parser.parse_int(dur_token)
    if dur is None:
        return err("NUM")
    if dur <= 0 or dur > 3600000:
        return err("RANGE")
    if store.lookup(state["store"], vid) is not None:
        return err("DUP_VIDEO")
    if len(state["store"]) >= store.MAX_VIDEOS:
        return err("LIMIT")
    store.create_video(state["store"], vid, src, dst, dur)
    return ["OK SETUP %s %s %s %d" % (vid, src, dst, dur)]


def do_add(state, args):
    if len(args) < 5:
        return err("ARGC")
    if not parser.valid_id(args[0]):
        return err("BAD_ID")
    video = store.lookup(state["store"], args[0])
    if video is None:
        return err("NO_VIDEO")
    index = parser.parse_index(args[1])
    if index is None:
        return err("NUM")
    start = parser.parse_int(args[2])
    end = parser.parse_int(args[3])
    if start is None or end is None:
        return err("NUM")
    text = parser.parse_text(args, 4)
    if text is None:
        return err("TEXT")
    if start < 0 or end <= start or end > video.dur:
        return err("RANGE")
    if video.find(index) is not None:
        return err("DUP_INDEX")
    if video.count() >= store.MAX_CUES:
        return err("LIMIT")
    cue = store.Cue(index, start, end, text, "", "raw")
    store.insert_cue(video, cue)
    history.push(state["history"], {
        "op": "ADD",
        "vid": video.vid,
        "before": [],
        "after": [store.snapshot(cue)],
    })
    return ["OK ADD %s %d" % (video.vid, index)]


def do_trans(state, args):
    if len(args) < 3:
        return err("ARGC")
    if not parser.valid_id(args[0]):
        return err("BAD_ID")
    video = store.lookup(state["store"], args[0])
    if video is None:
        return err("NO_VIDEO")
    index = parser.parse_index(args[1])
    if index is None:
        return err("NUM")
    cue = video.find(index)
    if cue is None:
        return err("NO_CUE")
    text = parser.parse_text(args, 2)
    if text is None:
        return err("TEXT")
    before = store.snapshot(cue)
    cue.trans = text
    cue.status = "manual"
    history.push(state["history"], {
        "op": "TRANS",
        "vid": video.vid,
        "before": [before],
        "after": [store.snapshot(cue)],
    })
    return ["OK TRANS %s %d manual" % (video.vid, index)]


def do_edit(state, args):
    if len(args) != 4:
        return err("ARGC")
    if not parser.valid_id(args[0]):
        return err("BAD_ID")
    video = store.lookup(state["store"], args[0])
    if video is None:
        return err("NO_VIDEO")
    index = parser.parse_index(args[1])
    if index is None:
        return err("NUM")
    cue = video.find(index)
    if cue is None:
        return err("NO_CUE")
    start = parser.parse_int(args[2])
    end = parser.parse_int(args[3])
    if start is None or end is None:
        return err("NUM")
    if start < 0 or end <= start or end > video.dur:
        return err("RANGE")
    before = store.snapshot(cue)
    cue.start = start
    cue.end = end
    history.push(state["history"], {
        "op": "EDIT",
        "vid": video.vid,
        "before": [before],
        "after": [store.snapshot(cue)],
    })
    return ["OK EDIT %s %d %d %d" % (video.vid, index, start, end)]


def do_del(state, args):
    if len(args) != 2:
        return err("ARGC")
    if not parser.valid_id(args[0]):
        return err("BAD_ID")
    video = store.lookup(state["store"], args[0])
    if video is None:
        return err("NO_VIDEO")
    index = parser.parse_index(args[1])
    if index is None:
        return err("NUM")
    cue = video.find(index)
    if cue is None:
        return err("NO_CUE")
    before = store.snapshot(cue)
    store.remove_cue(video, index)
    history.push(state["history"], {
        "op": "DEL",
        "vid": video.vid,
        "before": [before],
        "after": [],
    })
    return ["OK DEL %s %d" % (video.vid, index)]


def do_auto(state, args):
    if len(args) != 1:
        return err("ARGC")
    if not parser.valid_id(args[0]):
        return err("BAD_ID")
    video = store.lookup(state["store"], args[0])
    if video is None:
        return err("NO_VIDEO")
    before = []
    after = []
    for cue in video.sorted_cues():
        if cue.status != "raw":
            continue
        before.append(store.snapshot(cue))
        cue.trans = translate_text(cue.text, video.dst)
        cue.status = "auto"
        after.append(store.snapshot(cue))
    if before:
        history.push(state["history"], {
            "op": "AUTO",
            "vid": video.vid,
            "before": before,
            "after": after,
        })
    return ["OK AUTO %s %d" % (video.vid, len(before))]
