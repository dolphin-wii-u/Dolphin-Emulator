#include "dolphin_profile.hpp"

#include <algorithm>
#include <sstream>

namespace dolphin2612 {

std::string backend_name(VideoBackend backend) {
    switch (backend) {
        case VideoBackend::Vulkan:
            return "Vulkan";
        case VideoBackend::Direct3D12:
            return "D3D12";
        case VideoBackend::OpenGL:
            return "OGL";
    }
    return "Vulkan";
}

VideoBackend parse_backend(const std::string& raw) {
    std::string low = raw;
    std::transform(low.begin(), low.end(), low.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    if (low == "d3d12" || low == "dx12" || low == "direct3d12") {
        return VideoBackend::Direct3D12;
    }
    if (low == "ogl" || low == "opengl") {
        return VideoBackend::OpenGL;
    }
    return VideoBackend::Vulkan;
}

std::vector<std::string> validate_profile(const RuntimeProfile& profile) {
    std::vector<std::string> warnings;
    if (profile.internal_scale == 0 || profile.internal_scale > 8) {
        warnings.push_back("internal_scale should be between 1 and 8 (1x..8x EFB).");
    }
    if (profile.netplay_buffer_frames < 2) {
        warnings.push_back("netplay_buffer_frames < 2 may cause input stalls over WAN.");
    }
    if (profile.backend == VideoBackend::OpenGL && profile.async_ubershaders) {
        warnings.push_back("Vulkan or D3D12 is preferred over OpenGL for async ubershaders.");
    }
    return warnings;
}

std::string render_gfx_ini(const RuntimeProfile& profile) {
    std::ostringstream out;
    out << "# Dolphin 2612 Generated Graphics Preset\n";
    out << "[Hardware]\n";
    out << "GFXBackend = " << backend_name(profile.backend) << "\n";
    out << "VSync = False\n\n";
    out << "[Settings]\n";
    out << "InternalResolution = " << profile.internal_scale << "\n";
    out << "ShaderCompilationMode = " << (profile.async_ubershaders ? 2 : 0) << "\n";
    out << "ShowXFBResolution = " << (profile.xfb_resolution_osd ? "True" : "False") << "\n";
    out << "Fastmem = " << (profile.jit_fastmem ? "True" : "False") << "\n\n";
    out << "[Audio]\n";
    out << "RetroAchievementsAudio = " << (profile.retroachievements_audio ? "True" : "False") << "\n";
    out << "GBASplitAudioOutput = " << (profile.gba_split_audio ? "True" : "False") << "\n\n";
    out << "[NetPlay]\n";
    out << "BufferFrames = " << profile.netplay_buffer_frames << "\n";
    return out.str();
}

}  // namespace dolphin2612
