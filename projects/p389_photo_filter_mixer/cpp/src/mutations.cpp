#include "app.hpp"

static std::vector<std::string> err(const std::string &code) {
    std::vector<std::string> out;
    out.push_back("ERR " + code);
    return out;
}

std::vector<std::string> cmd_def(Store &st, const std::vector<std::string> &args) {
    if (args.size() < 2) {
        return err("SYNTAX");
    }
    std::string fid;
    if (!parse_ident(args[0], fid)) {
        return err("SYNTAX");
    }
    std::string op = args[1];
    bool known = op == "TINT" || op == "SCALE" || op == "CONTRAST" ||
                 op == "INVERT" || op == "GRAY" || op == "DUOTONE" || op == "CHAIN";
    if (!known) {
        return err("SYNTAX");
    }
    if (st.find_filter(fid) != NULL) {
        return err("EXISTS");
    }
    int a = 0;
    int b = 0;
    int c = 0;
    std::string r1;
    std::string r2;
    std::vector<std::string> tail;
    std::vector<int> vals;
    if (op == "TINT") {
        if (args.size() != 5) {
            return err("SYNTAX");
        }
        tail.assign(args.begin() + 2, args.end());
        if (!parse_ints(tail, -255, 255, vals)) {
            return err("ARG");
        }
        a = vals[0];
        b = vals[1];
        c = vals[2];
    } else if (op == "SCALE") {
        if (args.size() != 5) {
            return err("SYNTAX");
        }
        tail.assign(args.begin() + 2, args.end());
        if (!parse_ints(tail, 0, 20000, vals)) {
            return err("ARG");
        }
        a = vals[0];
        b = vals[1];
        c = vals[2];
    } else if (op == "CONTRAST") {
        if (args.size() != 3) {
            return err("SYNTAX");
        }
        if (!parse_int(args[2], 0, 20000, a)) {
            return err("ARG");
        }
    } else if (op == "DUOTONE") {
        if (args.size() != 4) {
            return err("SYNTAX");
        }
        if (!parse_int(args[2], 0, 255, a)) {
            return err("ARG");
        }
        if (!parse_int(args[3], 0, 255, b)) {
            return err("ARG");
        }
    } else if (op == "CHAIN") {
        if (args.size() != 4) {
            return err("SYNTAX");
        }
        if (!parse_ident(args[2], r1) || !parse_ident(args[3], r2)) {
            return err("SYNTAX");
        }
        if (st.find_filter(r1) == NULL || st.find_filter(r2) == NULL) {
            return err("NO_FILTER");
        }
    } else if (args.size() != 2) {
        return err("SYNTAX");
    }
    if (st.filters.size() >= 64) {
        return err("LIMIT");
    }
    Filter filt;
    filt.id = fid;
    filt.op = op;
    filt.a = a;
    filt.b = b;
    filt.c = c;
    filt.r1 = r1;
    filt.r2 = r2;
    st.add_filter(filt);
    std::vector<std::string> out;
    out.push_back("OK DEF " + fid + " " + op);
    return out;
}

std::vector<std::string> cmd_load(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return err("SYNTAX");
    }
    std::string iid;
    if (!parse_ident(args[0], iid)) {
        return err("SYNTAX");
    }
    if (st.find_image(iid) != NULL) {
        return err("EXISTS");
    }
    int w = 0;
    int h = 0;
    int seed = 0;
    if (!parse_int(args[1], 1, 32, w) || !parse_int(args[2], 1, 32, h) ||
        !parse_int(args[3], 0, 2147483647, seed)) {
        return err("ARG");
    }
    if (w * h > 1024) {
        return err("ARG");
    }
    if (st.images.size() >= 32) {
        return err("LIMIT");
    }
    Image img;
    img.id = iid;
    img.w = w;
    img.h = h;
    img.n = w * h;
    img.rev = 0;
    img.px = make_pixels(img.n, seed);
    st.add_image(img);
    std::vector<std::string> out;
    out.push_back("OK LOAD " + iid + " " + std::to_string(w) + " " + std::to_string(h) +
                  " px=" + std::to_string(img.n));
    return out;
}

std::vector<std::string> cmd_apply(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return err("SYNTAX");
    }
    std::string iid;
    std::string fid;
    if (!parse_ident(args[0], iid) || !parse_ident(args[1], fid)) {
        return err("SYNTAX");
    }
    Image *img = st.find_image(iid);
    if (img == NULL) {
        return err("NO_IMG");
    }
    Filter *filt = st.find_filter(fid);
    if (filt == NULL) {
        return err("NO_FILTER");
    }
    int bp = 0;
    if (!parse_int(args[2], 0, 10000, bp)) {
        return err("ARG");
    }
    if (!can_push(*img)) {
        return err("HIST_FULL");
    }
    push_snapshot(*img);
    img->px = apply_buffer(st, img->px, *filt, bp);
    img->rev += 1;
    std::vector<std::string> out;
    out.push_back("OK APPLY " + iid + " " + fid + " bp=" + std::to_string(bp) +
                  " rev=" + std::to_string(img->rev));
    return out;
}

std::vector<std::string> cmd_mix(Store &st, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return err("SYNTAX");
    }
    std::string iid;
    std::string fa;
    std::string fb;
    if (!parse_ident(args[0], iid) || !parse_ident(args[1], fa) || !parse_ident(args[2], fb)) {
        return err("SYNTAX");
    }
    Image *img = st.find_image(iid);
    if (img == NULL) {
        return err("NO_IMG");
    }
    Filter *left = st.find_filter(fa);
    Filter *right = st.find_filter(fb);
    if (left == NULL || right == NULL) {
        return err("NO_FILTER");
    }
    int t = 0;
    if (!parse_int(args[3], 0, 10000, t)) {
        return err("ARG");
    }
    if (!can_push(*img)) {
        return err("HIST_FULL");
    }
    push_snapshot(*img);
    img->px = mix_buffer(st, img->px, *left, *right, t);
    img->rev += 1;
    std::vector<std::string> out;
    out.push_back("OK MIX " + iid + " " + fa + " " + fb + " t=" + std::to_string(t) +
                  " rev=" + std::to_string(img->rev));
    return out;
}
