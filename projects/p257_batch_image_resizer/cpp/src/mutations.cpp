#include "app.hpp"

std::pair<int, int> planDimensions(int src_w, int src_h, int box_w,
                                   int box_h, const std::string &mode) {
    if (mode == "FIT") {
        long long scale_w = static_cast<long long>(box_w) * 10000 / src_w;
        long long scale_h = static_cast<long long>(box_h) * 10000 / src_h;
        long long scale = scale_w < scale_h ? scale_w : scale_h;
        long long out_w = static_cast<long long>(src_w) * scale / 10000;
        long long out_h = static_cast<long long>(src_h) * scale / 10000;
        if (out_w < 1) {
            out_w = 1;
        }
        if (out_h < 1) {
            out_h = 1;
        }
        return std::make_pair(static_cast<int>(out_w), static_cast<int>(out_h));
    }
    return std::make_pair(box_w, box_h);
}

static std::string addImage(State &state, const std::vector<std::string> &args) {
    int image_id = parseId(args[0]);
    std::string fmt = parseFormat(args[1]);
    int src_w = parseDimension(args[2]);
    int src_h = parseDimension(args[3]);
    int box_w = parseDimension(args[4]);
    int box_h = parseDimension(args[5]);
    if (findImage(state, image_id) != NULL) {
        throw CliError("DUPLICATE_ID");
    }
    std::pair<int, int> out = planDimensions(src_w, src_h, box_w, box_h, "FIT");
    state.images[image_id] = createImage(
        image_id, fmt, src_w, src_h, box_w, box_h, out.first, out.second);
    std::ostringstream line;
    line << "ADD " << image_id << " " << out.first << " " << out.second;
    return line.str();
}

static std::string configureImage(State &state, const std::vector<std::string> &args) {
    int image_id = parseId(args[0]);
    std::string mode = parseMode(args[1]);
    std::string algo = parseAlgo(args[2]);
    Image *item = findImage(state, image_id);
    if (item == NULL) {
        throw CliError("NOT_FOUND");
    }
    item->mode = mode;
    item->algo = algo;
    std::pair<int, int> out = planDimensions(
        item->src_w, item->src_h, item->box_w, item->box_h, mode);
    item->out_w = out.first;
    item->out_h = out.second;
    item->status = "PENDING";
    item->out_bytes = 0;
    item->saved = 0;
    std::ostringstream line;
    line << "SET " << image_id << " " << mode << " " << algo << " "
         << out.first << " " << out.second;
    return line.str();
}

static std::string resizeImage(State &state, const std::vector<std::string> &args) {
    int image_id = parseId(args[0]);
    Image *item = findImage(state, image_id);
    if (item == NULL) {
        throw CliError("NOT_FOUND");
    }
    if (item->status == "DONE") {
        throw CliError("ALREADY_DONE");
    }
    item->out_bytes = estimateBytes(*item);
    item->saved = sourceBytes(*item) - item->out_bytes;
    item->status = "DONE";
    std::ostringstream line;
    line << "RESIZE " << image_id << " " << item->out_w << " "
         << item->out_h << " " << item->out_bytes << " " << item->saved;
    return line.str();
}

static std::string deleteImage(State &state, const std::vector<std::string> &args) {
    int image_id = parseId(args[0]);
    if (findImage(state, image_id) == NULL) {
        throw CliError("NOT_FOUND");
    }
    state.images.erase(image_id);
    std::ostringstream line;
    line << "DEL " << image_id;
    return line.str();
}

std::string applyMutation(State &state, const std::string &command,
                          const std::vector<std::string> &args) {
    if (command == "ADD") {
        return addImage(state, args);
    }
    if (command == "SET") {
        return configureImage(state, args);
    }
    if (command == "RESIZE") {
        return resizeImage(state, args);
    }
    return deleteImage(state, args);
}
