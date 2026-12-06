"""Validated state transitions for nodes and directed edges."""

from parser import clamp_int, valid_color, valid_id, valid_label, valid_title


def create_node(graph, history, args):
    if len(args) != 4:
        return ["ERR BAD_ARG"]
    node_id, title, color, weight_text = args
    if not valid_id(node_id) or not valid_title(title):
        return ["ERR BAD_ARG"]
    if not valid_color(color):
        return ["ERR BAD_ARG"]
    weight = clamp_int(weight_text, 0, 1000)
    if weight is None:
        return ["ERR BAD_ARG"]
    if graph.has_node(node_id):
        return ["ERR DUP_ID"]
    graph.add_node(node_id, title, color, weight)
    history.record({"kind": "add_node", "id": node_id})
    lines = ["OK NODE " + node_id]
    lines.append("NODE %s %s %s %d" % (node_id, title, color, weight))
    return lines


def create_edge(graph, history, args):
    if len(args) != 4:
        return ["ERR BAD_ARG"]
    src, dst, label, weight_text = args
    if not valid_id(src) or not valid_id(dst) or not valid_label(label):
        return ["ERR BAD_ARG"]
    weight = clamp_int(weight_text, 1, 1000)
    if weight is None:
        return ["ERR BAD_ARG"]
    if src == dst:
        return ["ERR SELF_EDGE"]
    if not graph.has_node(src) or not graph.has_node(dst):
        return ["ERR NO_NODE"]
    if graph.has_edge(src, dst):
        return ["ERR DUP_EDGE"]
    graph.add_edge(src, dst, label, weight)
    history.record({"kind": "add_edge", "src": src, "dst": dst})
    lines = ["OK EDGE %s %s" % (src, dst)]
    lines.append("EDGE %s %s %s %d" % (src, dst, label, weight))
    return lines


def delete_node(graph, history, args):
    if len(args) != 1:
        return ["ERR BAD_ARG"]
    node_id = args[0]
    if not valid_id(node_id):
        return ["ERR BAD_ARG"]
    if not graph.has_node(node_id):
        return ["ERR NO_NODE"]
    node = graph.nodes[node_id]
    removed_keys = graph.incident_edges(node_id)
    saved = []
    for key in removed_keys:
        edge = graph.edges[key]
        saved.append({"src": edge["src"], "dst": edge["dst"],
                      "label": edge["label"], "weight": edge["weight"]})
        graph.remove_edge(key[0], key[1])
    del graph.nodes[node_id]
    del graph.out[node_id]
    del graph.indeg[node_id]
    history.record({"kind": "del_node", "id": node_id, "node": node, "edges": saved})
    return ["OK DELNODE %s %d" % (node_id, len(saved))]


def delete_edge(graph, history, args):
    if len(args) != 2:
        return ["ERR BAD_ARG"]
    src, dst = args
    if not valid_id(src) or not valid_id(dst):
        return ["ERR BAD_ARG"]
    if not graph.has_edge(src, dst):
        return ["ERR NO_EDGE"]
    edge = graph.edges[(src, dst)]
    graph.remove_edge(src, dst)
    history.record({"kind": "del_edge", "src": src, "dst": dst,
                    "label": edge["label"], "weight": edge["weight"]})
    return ["OK DELEDGE %s %s" % (src, dst)]
