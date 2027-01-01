#pragma once
#include "LibDJ/Events/Event.hpp"
#include "LibDJ/Playlist.hpp"

namespace LibDJ::Events {
    class PlayListLoadedEvent: public Event {
    public:
        PlayListLoadedEvent(LibDJ::Playlist playlist);
        ~PlayListLoadedEvent() override = default;

        [[nodiscard]] Playlist GetPlaylist() const;


    private:
        Playlist _playlist;
    };
}