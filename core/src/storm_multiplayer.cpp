#include "storm_multiplayer.hpp"
#include <cstring>

namespace storm {

int MultiplayerManager::start(int platform, const char* game_title, int mode, const char* host_ip, int port, int clock_port, const char* room_name) {
    (void)host_ip;
    (void)clock_port;
    std::lock_guard<std::mutex> lock(mu_);
    platform_ = platform;
    port_ = port > 0 ? port : 54320;
    room_name_ = room_name ? room_name : "STORM JAGUAR Room";
    game_title_ = game_title ? game_title : "";
    mode_.store(mode, std::memory_order_release);
    return 0;
}

void MultiplayerManager::stop() {
    mode_.store(STORM_LINK_NONE, std::memory_order_release);
}

void MultiplayerManager::tick_frame() {}

void MultiplayerManager::get_status(StormJaguarLinkStatus* out_status) const {
    if (!out_status) return;
    std::memset(out_status, 0, sizeof(*out_status));
    std::lock_guard<std::mutex> lock(mu_);
    out_status->mode = mode_.load(std::memory_order_acquire);
    out_status->connected = 0;
    out_status->player_id = 0;
    out_status->player_count = 1;
    out_status->port = port_;
    std::strncpy(out_status->room_name, room_name_.c_str(), sizeof(out_status->room_name) - 1);
    std::strncpy(out_status->status_text, "Idle", sizeof(out_status->status_text) - 1);
}

int MultiplayerManager::poll_printer_image(uint32_t*, int, int*, int*) {
    return 0;
}

int MultiplayerManager::discover_lan_rooms(StormJaguarLanRoom*, int, int) {
    return 0;
}

} // namespace storm
