#pragma once
#include "Hotel.h"
#include "Room.h"
#include "sqlite3.h"
#include <string>
#include <memory>
#include <sstream>
#include <iomanip>
#include <stdexcept>

class HotelDb {
private:
    sqlite3* db;
    std::string dbPath;
    bool isOpen;

    bool execute(const char* sql);

public:
    HotelDb(const std::string& path = "hotel.db");
    ~HotelDb();

    bool init();
    void loadRooms(Hotel& hotel);
    bool insertRoom(const Room* room);
    bool updateRoom(const Room* room);
    bool deleteRoom(int roomNumber);
    bool clearAllRooms();
    bool saveAllRooms(const Hotel& hotel);
    void close();
};
