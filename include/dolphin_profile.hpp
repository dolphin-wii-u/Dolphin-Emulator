#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace dolphin2612 {

enum class VideoBackend {
    Vulkan,
    Direct3D12,
    OpenGL,
};

struct RuntimeProfile {
    VideoBackend backend = VideoBackend::Vulkan;
    std::uint32_t internal_scale = 3;
    bool async_ubershaders = true;
    bool xfb_resolution_osd = false;
    bool retroachievements_audio = true;
    bool gba_split_audio = false;
    bool jit_fastmem = true;
    std::uint32_t netplay_buffer_frames = 4;
};

std::string backend_name(VideoBackend backend);
VideoBackend parse_backend(const std::string& raw);
std::string render_gfx_ini(const RuntimeProfile& profile);
std::vector<std::string> validate_profile(const RuntimeProfile& profile);

}  // namespace dolphin2612
