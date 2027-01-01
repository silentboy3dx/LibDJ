//
// Created by jmast on 31-12-2026.
//

#include "LibDJ/Client.hpp"
#include "LibDJ/Events/PlayListLoadedEvent.hpp"

#include <iostream>

#include "LibDJ/Playlist.hpp"


namespace LibDJ {
    Client::Client() {

        dispatcher = new Dispatcher();

        dispatcher->subscribe<PlayListLoadedEvent>(
            [this](const PlayListLoadedEvent& event) {
               if (playlistLoadedCallback) {
                   playlistLoadedCallback(event);
               }
            }
        );
    }


    void Client::LoadPlaylist(std::string name) const {

        Playlist pl = Playlist(name);
        PlayListLoadedEvent evt = PlayListLoadedEvent(pl);
        dispatcher->fire(evt);
    }


    void Client::OnPlaylistLoaded(TaskCallback cb) {
        playlistLoadedCallback = std::move(cb);
    }
}
