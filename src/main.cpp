#include "dolphin_profile.hpp"

#include <iostream>
#include <string>

int main(int argc, char** argv) {
    dolphin2612::RuntimeProfile profile;
    bool emit_ini = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--backend" && i + 1 < argc) {
            profile.backend = dolphin2612::parse_backend(argv[++i]);
        } else if (arg == "--scale" && i + 1 < argc) {
            profile.internal_scale = static_cast<std::uint32_t>(std::stoul(argv[++i]));
        } else if (arg == "--xfb-osd") {
            profile.xfb_resolution_osd = true;
        } else if (arg == "--gba-split-audio") {
            profile.gba_split_audio = true;
        } else if (arg == "--emit-ini") {
            emit_ini = true;
        }
    }

    auto warnings = dolphin2612::validate_profile(profile);
    for (const auto& w : warnings) {
        std::cerr << "[warn] " << w << "\n";
    }

    if (emit_ini) {
        std::cout << dolphin2612::render_gfx_ini(profile);
    } else {
        std::cout << "Dolphin 2612 Profile Ready | Backend="
                  << dolphin2612::backend_name(profile.backend)
                  << " | Scale=" << profile.internal_scale << "x"
                  << " | RA-Audio=" << (profile.retroachievements_audio ? "on" : "off")
                  << " | GBA-Split=" << (profile.gba_split_audio ? "on" : "off")
                  << "\n";
    }
    return 0;
}
