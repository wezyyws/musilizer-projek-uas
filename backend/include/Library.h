#ifndef MUSILIZER_LIBRARY_H
#define MUSILIZER_LIBRARY_H

#include "Song.h"

#include <string>
#include <vector>

namespace Musilizer {

class Library {
public:
    Library();
    ~Library();

    Library(const Library& other) = delete;
    Library& operator=(const Library& other) = delete;

    void addSong(const Song& song);
    bool deleteSong(int id);
    Song* searchSong(const std::string& keyword) const;
    std::vector<Song> listSongs() const;
    void clear();
    bool isEmpty() const;

private:
    Song* head;

    bool containsId(int id) const;
};

} // namespace Musilizer

#endif // MUSILIZER_LIBRARY_H
