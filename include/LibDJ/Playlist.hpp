#pragma once
#include <string>

namespace LibDJ {
    class Playlist {
    public:

        Playlist(std::string name);

        [[nodiscard]] std::string GetName() const;

    private:
        std::string  _name;
    };
}