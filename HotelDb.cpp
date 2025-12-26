#include "HotelDb.h"

HotelDb::HotelDb(const std::string& path)
    : db(nullptr), dbPath(path), isOpen(false) {
}

HotelDb::~HotelDb() {
    close();
}

bool HotelDb::execute(const char* sql) {
    char* errMsg = nullptr;
    bool result = sqlite3_exec(db, sql, nullptr, nullptr, &errMsg) == SQLITE_OK;
    if (!result && errMsg) {
        sqlite3_free(errMsg);
    }
    return result;
}

bool HotelDb::init() {
    if (sqlite3_open(dbPath.c_str(), &db) != SQLITE_OK) {
        db = nullptr;
        return false;
    }

    const char* createTable = R"(
        CREATE TABLE IF NOT EXISTS rooms (
            room_number     INTEGER PRIMARY KEY,
            room_type       INTEGER NOT NULL CHECK(room_type IN (0, 1)),
            base_price      REAL    NOT NULL CHECK(base_price > 0),
            discount_type   INTEGER NOT NULL CHECK(discount_type IN (0, 1)),
            discount_percent REAL   NOT NULL DEFAULT 0.0 CHECK(discount_percent >= 0)
        )
    )";

    bool result = execute(createTable);
    if (result) isOpen = true;
    return result;
}

void HotelDb::loadRooms(Hotel& hotel) {
    hotel.clearRooms();

    const char* sql =
        "SELECT room_number, room_type, base_price, "
        "       discount_type, discount_percent "
        "FROM rooms ORDER BY room_number";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        int    roomNumber = sqlite3_column_int(stmt, 0);
        int    roomType = sqlite3_column_int(stmt, 1);
        double basePrice = sqlite3_column_double(stmt, 2);
        int    discountType = sqlite3_column_int(stmt, 3);
        double discountPerc = sqlite3_column_double(stmt, 4);

        std::unique_ptr<PricingStrategy> strategy;
        if (discountType == 0) {
            strategy = std::make_unique<NoDiscount>();
        }
        else {
            strategy = std::make_unique<PercentageDiscount>(discountPerc);
        }

        Room* room = nullptr;
        if (roomType == 0) {
            room = new StandardRoom(roomNumber, basePrice, std::move(strategy));
        }
        else {
            room = new LuxuryRoom(roomNumber, basePrice, std::move(strategy));
        }

        if (room) {
            hotel.addRoom(room);
        }
    }

    sqlite3_finalize(stmt);
}

bool HotelDb::insertRoom(const Room* room) {
    if (!room) return false;

    const char* sql =
        "INSERT INTO rooms (room_number, room_type, base_price, "
        "                   discount_type, discount_percent) "
        "VALUES (?, ?, ?, ?, ?)";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(stmt, 1, room->getRoomNumber());
    sqlite3_bind_int(stmt, 2, (room->getRoomType() == "Standard") ? 0 : 1);
    sqlite3_bind_double(stmt, 3, room->getBasePrice());
    sqlite3_bind_int(stmt, 4, room->hasNoDiscount() ? 0 : 1);
    sqlite3_bind_double(stmt, 5, room->getDiscountPercentage());

    bool result = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    return result;
}

bool HotelDb::updateRoom(const Room* room) {
    if (!room) return false;

    const char* sql =
        "UPDATE rooms "
        "SET room_type = ?, base_price = ?, "
        "    discount_type = ?, discount_percent = ? "
        "WHERE room_number = ?";

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_int(stmt, 1, (room->getRoomType() == "Standard") ? 0 : 1);
    sqlite3_bind_double(stmt, 2, room->getBasePrice());
    sqlite3_bind_int(stmt, 3, room->hasNoDiscount() ? 0 : 1);
    sqlite3_bind_double(stmt, 4, room->getDiscountPercentage());
    sqlite3_bind_int(stmt, 5, room->getRoomNumber());

    bool result = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    return result;
}

bool HotelDb::deleteRoom(int roomNumber) {
    std::stringstream ss;
    ss << "DELETE FROM rooms WHERE room_number = " << roomNumber;
    return execute(ss.str().c_str());
}

bool HotelDb::clearAllRooms() {
    const char* sql = "DELETE FROM rooms";
    return execute(sql);
}

bool HotelDb::saveAllRooms(const Hotel& hotel) {
    if (!clearAllRooms()) return false;

    const std::vector<Room*>& rooms = hotel.getRooms();
    for (Room* room : rooms) {
        if (!insertRoom(room)) return false;
    }
    return true;
}

void HotelDb::close() {
    if (db) {
        sqlite3_close(db);
        db = nullptr;
        isOpen = false;
    }
}
