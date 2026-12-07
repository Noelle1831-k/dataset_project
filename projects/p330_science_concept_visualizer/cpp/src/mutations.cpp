#include "app.hpp"

std::string add_scene(Store &store, History &hist,
                      const std::vector<std::string> &args) {
    if (args.size() != 7) {
        return "ERR BAD_ARGS";
    }
    const std::string &sid = args[0];
    if (!is_valid_id(sid)) {
        return "ERR BAD_ID";
    }
    if (store.has(sid)) {
        return "ERR DUP_ID";
    }
    std::string domain;
    if (!normalize_domain(args[1], domain)) {
        return "ERR BAD_DOMAIN";
    }
    if (!is_word(args[2], 20)) {
        return "ERR BAD_TITLE";
    }
    ll duration = 0;
    ll layers = 0;
    ll complexity = 0;
    std::string err;
    if (!int_in_range(args[3], 100, 600000, duration, err)) {
        return "ERR " + err;
    }
    if (!int_in_range(args[4], 1, 64, layers, err)) {
        return "ERR " + err;
    }
    if (!int_in_range(args[5], 0, 10000, complexity, err)) {
        return "ERR " + err;
    }
    std::vector<std::string> tags;
    if (!split_tags(args[6], tags)) {
        return "ERR BAD_TAGS";
    }
    hist.record(store);
    Scene scene;
    scene.sid = sid;
    scene.domain = domain;
    scene.title = args[2];
    scene.duration = static_cast<int>(duration);
    scene.layers = static_cast<int>(layers);
    scene.complexity = static_cast<int>(complexity);
    scene.tags = tags;
    scene.revision = 1;
    store.put(scene);
    return "OK ADD " + sid + " " + std::to_string(scene.revision);
}

std::string update_scene(Store &store, History &hist,
                         const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR BAD_ARGS";
    }
    const std::string &sid = args[0];
    const std::string &field = args[1];
    const std::string &value = args[2];
    if (!is_valid_id(sid)) {
        return "ERR BAD_ID";
    }
    Scene *scene = store.find(sid);
    if (scene == NULL) {
        return "ERR NO_ID";
    }
    if (field != "duration" && field != "layers" && field != "complexity" &&
        field != "title" && field != "tags" && field != "domain") {
        return "ERR BAD_FIELD";
    }
    ll num = 0;
    std::string err;
    std::string domain;
    std::vector<std::string> tags;
    if (field == "duration") {
        if (!int_in_range(value, 100, 600000, num, err)) {
            return "ERR " + err;
        }
    } else if (field == "layers") {
        if (!int_in_range(value, 1, 64, num, err)) {
            return "ERR " + err;
        }
    } else if (field == "complexity") {
        if (!int_in_range(value, 0, 10000, num, err)) {
            return "ERR " + err;
        }
    } else if (field == "domain") {
        if (!normalize_domain(value, domain)) {
            return "ERR BAD_DOMAIN";
        }
    } else if (field == "title") {
        if (!is_word(value, 20)) {
            return "ERR BAD_TITLE";
        }
    } else {
        if (!split_tags(value, tags)) {
            return "ERR BAD_TAGS";
        }
    }
    hist.record(store);
    if (field == "duration") {
        scene->duration = static_cast<int>(num);
    } else if (field == "layers") {
        scene->layers = static_cast<int>(num);
    } else if (field == "complexity") {
        scene->complexity = static_cast<int>(num);
    } else if (field == "domain") {
        scene->domain = domain;
    } else if (field == "title") {
        scene->title = value;
    } else {
        scene->tags = tags;
    }
    scene->revision += 1;
    return "OK UPD " + sid + " " + std::to_string(scene->revision);
}

std::string delete_scene(Store &store, History &hist,
                         const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR BAD_ARGS";
    }
    const std::string &sid = args[0];
    if (!is_valid_id(sid)) {
        return "ERR BAD_ID";
    }
    if (!store.has(sid)) {
        return "ERR NO_ID";
    }
    hist.record(store);
    store.remove(sid);
    return "OK DEL " + sid;
}

std::string link_scenes(Store &store, History &hist,
                        const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR BAD_ARGS";
    }
    const std::string &a = args[0];
    const std::string &b = args[1];
    if (!is_valid_id(a) || !is_valid_id(b)) {
        return "ERR BAD_ID";
    }
    if (!store.has(a) || !store.has(b)) {
        return "ERR NO_ID";
    }
    if (a == b) {
        return "ERR BAD_LINK";
    }
    ll weight = 0;
    std::string err;
    if (!int_in_range(args[2], 1, 1000, weight, err)) {
        return "ERR " + err;
    }
    std::string key = edge_key(a, b);
    std::map<std::string, int>::iterator it = store.edges.find(key);
    if (it != store.edges.end() && it->second == static_cast<int>(weight)) {
        return "ERR BAD_LINK";
    }
    hist.record(store);
    store.set_edge(a, b, static_cast<int>(weight));
    return "OK LINK " + a + " " + b + " " + std::to_string(weight);
}
