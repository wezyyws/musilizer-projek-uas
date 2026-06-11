#ifndef MUSILIZER_SONG_H
#define MUSILIZER_SONG_H

#include <string>

namespace Musilizer {

struct Song {
    int id;
    std::string title;
    std::string artist;
    std::string genre;
    int duration;
    int priority;
    Song* next;

    Song();
    Song(int id,
         const std::string& title,
         const std::string& artist,
         const std::string& genre,
         int duration,
         int priority);
};

} // namespace Musilizer

#endif // MUSILIZER_SONG_H
