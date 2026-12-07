"""Image inspection queries: counts, coverage ratio and bbox reporting."""

from parser import need_argc, need_id
from store import bbox_of


def coverage_bps(subject, pixels):
    """Subject coverage expressed in basis points with floor semantics."""
    if pixels <= 0:
        return 0
    return (subject * 10000) // pixels


def subject_mean(image):
    """Floor mean tone over subject pixels, zero when the subject is empty."""
    total = 0
    count = 0
    for i in range(len(image.pixels)):
        if image.mask[i] == 0:
            total += image.pixels[i]
            count += 1
    if count == 0:
        return 0
    return total // count


def bbox_text(image):
    """Render the subject bounding box as comma separated coordinates."""
    box = bbox_of(image)
    if box is None:
        return "-"
    return str(box[0]) + "," + str(box[1]) + "," + str(box[2]) + "," + str(box[3])


def cmd_query(store, history, args):
    """Report the current derived metrics of one canvas."""
    need_argc(args, 1)
    image_id = need_id(args[0])
    image = store.lookup(image_id)
    subj = image.subject_count()
    pixels = len(image.pixels)
    bg = pixels - subj
    ratio = coverage_bps(subj, pixels)
    mean = subject_mean(image)
    parts = [
        "IMG", image_id, str(image.width), str(image.height),
        str(subj), str(bg), str(ratio), str(mean), bbox_text(image),
    ]
    return [" ".join(parts)]
