from parser import CliError
import store


def plan_dimensions(src_w, src_h, box_w, box_h, mode):
    if mode == "FIT":
        scale_w = box_w * 10000 // src_w
        scale_h = box_h * 10000 // src_h
        scale = scale_w if scale_w < scale_h else scale_h
        out_w = src_w * scale // 10000
        out_h = src_h * scale // 10000
        if out_w < 1:
            out_w = 1
        if out_h < 1:
            out_h = 1
        return out_w, out_h
    return box_w, box_h


def add_image(state, image_id, fmt, src_w, src_h, box_w, box_h):
    if store.find_image(state, image_id) is not None:
        raise CliError("DUPLICATE_ID")
    out_w, out_h = plan_dimensions(src_w, src_h, box_w, box_h, "FIT")
    state.images[image_id] = store.create_image(
        image_id, fmt, src_w, src_h, box_w, box_h, out_w, out_h
    )
    return ("ADD", image_id, out_w, out_h)


def configure_image(state, image_id, mode, algo):
    item = store.find_image(state, image_id)
    if item is None:
        raise CliError("NOT_FOUND")
    item.mode = mode
    item.algo = algo
    item.out_w, item.out_h = plan_dimensions(
        item.src_w, item.src_h, item.box_w, item.box_h, mode
    )
    item.status = "PENDING"
    item.out_bytes = 0
    item.saved = 0
    return ("SET", image_id, mode, algo, item.out_w, item.out_h)


def resize_image(state, image_id):
    item = store.find_image(state, image_id)
    if item is None:
        raise CliError("NOT_FOUND")
    if item.status == "DONE":
        raise CliError("ALREADY_DONE")
    item.out_bytes = store.estimate_bytes(item)
    item.saved = store.source_bytes(item) - item.out_bytes
    item.status = "DONE"
    return ("RESIZE", image_id, item.out_w, item.out_h, item.out_bytes, item.saved)


def delete_image(state, image_id):
    item = store.find_image(state, image_id)
    if item is None:
        raise CliError("NOT_FOUND")
    del state.images[image_id]
    return ("DEL", image_id)


def apply_mutation(state, command, args):
    if command == "ADD":
        return add_image(state, args[0], args[1], args[2], args[3], args[4], args[5])
    if command == "SET":
        return configure_image(state, args[0], args[1], args[2])
    if command == "RESIZE":
        return resize_image(state, args[0])
    return delete_image(state, args[0])
