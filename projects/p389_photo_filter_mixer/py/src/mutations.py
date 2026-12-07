"""State transitions: define filters, load images, apply and mix filters."""

from parser import ints, parse_ident, parse_int
from store import MAX_FILTERS, MAX_IMAGES, MAX_PIXELS, Filter, Image
import analytics
import history

OPS = ("TINT", "SCALE", "CONTRAST", "INVERT", "GRAY", "DUOTONE", "CHAIN")

def define(store, args):
    """DEF <fid> <op> ... -- validate arity and ranges, then register."""
    if len(args) < 2:
        return ["ERR SYNTAX"]
    fid = parse_ident(args[0])
    op = args[1]
    if fid is None or op not in OPS:
        return ["ERR SYNTAX"]
    if store.find_filter(fid) is not None:
        return ["ERR EXISTS"]
    refs = ()
    a = 0
    b = 0
    c = 0
    if op == "TINT":
        if len(args) != 5:
            return ["ERR SYNTAX"]
        vals = ints(args[2:], -255, 255)
        if vals is None:
            return ["ERR ARG"]
        a, b, c = vals
    elif op == "SCALE":
        if len(args) != 5:
            return ["ERR SYNTAX"]
        vals = ints(args[2:], 0, 20000)
        if vals is None:
            return ["ERR ARG"]
        a, b, c = vals
    elif op == "CONTRAST":
        if len(args) != 3:
            return ["ERR SYNTAX"]
        vals = ints(args[2:], 0, 20000)
        if vals is None:
            return ["ERR ARG"]
        a = vals[0]
    elif op == "DUOTONE":
        if len(args) != 4:
            return ["ERR SYNTAX"]
        vals = ints(args[2:], 0, 255)
        if vals is None:
            return ["ERR ARG"]
        a, b = vals
    elif op == "CHAIN":
        if len(args) != 4:
            return ["ERR SYNTAX"]
        r1 = parse_ident(args[2])
        r2 = parse_ident(args[3])
        if r1 is None or r2 is None:
            return ["ERR SYNTAX"]
        if store.find_filter(r1) is None or store.find_filter(r2) is None:
            return ["ERR NO_FILTER"]
        refs = (r1, r2)
    elif len(args) != 2:
        return ["ERR SYNTAX"]
    if len(store.filter_order) >= MAX_FILTERS:
        return ["ERR LIMIT"]
    store.add_filter(Filter(fid, op, a, b, c, refs))
    return ["OK DEF %s %s" % (fid, op)]

def load(store, args):
    """LOAD <iid> <w> <h> <seed> -- synthesize a fresh pixel buffer."""
    if len(args) != 4:
        return ["ERR SYNTAX"]
    iid = parse_ident(args[0])
    if iid is None:
        return ["ERR SYNTAX"]
    if store.find_image(iid) is not None:
        return ["ERR EXISTS"]
    w = parse_int(args[1], 1, 32)
    h = parse_int(args[2], 1, 32)
    seed = parse_int(args[3], 0, 2147483647)
    if w is None or h is None or seed is None:
        return ["ERR ARG"]
    if w * h > MAX_PIXELS:
        return ["ERR ARG"]
    if len(store.image_order) >= MAX_IMAGES:
        return ["ERR LIMIT"]
    img = Image(iid, w, h, seed)
    store.add_image(img)
    return ["OK LOAD %s %d %d px=%d" % (iid, w, h, img.n)]

def apply(store, args):
    """APPLY <iid> <fid> <bp> -- snapshot, transform, bump revision."""
    if len(args) != 3:
        return ["ERR SYNTAX"]
    iid = parse_ident(args[0])
    fid = parse_ident(args[1])
    if iid is None or fid is None:
        return ["ERR SYNTAX"]
    img = store.find_image(iid)
    if img is None:
        return ["ERR NO_IMG"]
    filt = store.find_filter(fid)
    if filt is None:
        return ["ERR NO_FILTER"]
    bp = parse_int(args[2], 0, 10000)
    if bp is None:
        return ["ERR ARG"]
    if not history.can_push(img):
        return ["ERR HIST_FULL"]
    history.push_snapshot(img)
    img.px = analytics.apply_buffer(store, img.px, filt, bp)
    rev = history.bump(img)
    return ["OK APPLY %s %s bp=%d rev=%d" % (iid, fid, bp, rev)]

def mix(store, args):
    """MIX <iid> <fa> <fb> <t> -- blend two filter renders."""
    if len(args) != 4:
        return ["ERR SYNTAX"]
    iid = parse_ident(args[0])
    fa = parse_ident(args[1])
    fb = parse_ident(args[2])
    if iid is None or fa is None or fb is None:
        return ["ERR SYNTAX"]
    img = store.find_image(iid)
    if img is None:
        return ["ERR NO_IMG"]
    left = store.find_filter(fa)
    right = store.find_filter(fb)
    if left is None or right is None:
        return ["ERR NO_FILTER"]
    t = parse_int(args[3], 0, 10000)
    if t is None:
        return ["ERR ARG"]
    if not history.can_push(img):
        return ["ERR HIST_FULL"]
    history.push_snapshot(img)
    img.px = analytics.mix_buffer(store, img.px, left, right, t)
    rev = history.bump(img)
    return ["OK MIX %s %s %s t=%d rev=%d" % (iid, fa, fb, t, rev)]
