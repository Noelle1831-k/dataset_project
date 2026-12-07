#include "app.hpp"

static std::string upperText(const std::string &text) {
    std::string value = text;
    for (std::size_t i = 0; i < value.size(); i += 1) {
        value[i] = static_cast<char>(std::toupper(value[i]));
    }
    return value;
}

std::vector<Image> filterImages(const State &state, const std::string &status) {
    std::string wanted = upperText(status);
    if (!wanted.empty() && wanted != "PENDING" && wanted != "DONE") {
        throw CliError("BAD_STATUS");
    }
    std::vector<Image> result;
    std::map<int, Image>::const_iterator it;
    for (it = state.images.begin(); it != state.images.end(); ++it) {
        if (wanted.empty() || it->second.status == wanted) {
            result.push_back(it->second);
        }
    }
    return result;
}

std::string formatItem(const Image &item) {
    std::ostringstream line;
    line << "ITEM " << item.image_id << " " << item.fmt << " "
         << item.src_w << " " << item.src_h << " " << item.box_w << " "
         << item.box_h << " " << item.mode << " " << item.algo << " "
         << item.status << " " << item.out_w << " " << item.out_h << " "
         << item.out_bytes << " " << item.saved;
    return line.str();
}

std::vector<std::string> listLines(const State &state, const std::string &status) {
    std::vector<Image> items = filterImages(state, status);
    std::vector<std::string> lines;
    std::ostringstream header;
    header << "LIST " << items.size();
    lines.push_back(header.str());
    for (std::size_t i = 0; i < items.size(); i += 1) {
        lines.push_back(formatItem(items[i]));
    }
    return lines;
}
