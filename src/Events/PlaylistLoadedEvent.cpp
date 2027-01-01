#include <utility>

#include "LibDJ/Events/PlayListLoadedEvent.hpp"

namespace LibDJ::Events {
    PlayListLoadedEvent::PlayListLoadedEvent(LibDJ::Playlist playlist): _playlist(std::move(playlist)) {
    }

    Playlist PlayListLoadedEvent::GetPlaylist() const {
        return _playlist;
    }
}
