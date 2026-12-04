#include "RoomDictionary.h"
#include <iostream>

int main()
{
    RoomDictionary rooms;

    // Test 1: Insert four key-value pairs into the dictionary.
    rooms.put(10, "Library");
    rooms.put(17, "Tutoring");
    rooms.put(11, "Cafeteria");
    rooms.put(24, "Computer Lab");

    // Test 2: Verify that the dictionary contains four entries.
    std::cout << "# of entries: " << rooms.size() << '\n';

    // Test 3: Find an existing key and display its associated value.
    std::optional<std::string> result = rooms.find(17);

    if (result.has_value())
    {
        std::cout << "Room 17: " << result.value() << '\n';
    }

    // Test 4: Search for a nonexistent key.
    std::optional<std::string> missing = rooms.find(31);

    if (!missing.has_value())
    {
        std::cout << "Room 31 was not found.\n";
    }

    // Test 5: Update an existing key and verify that no new entry is inserted.
    bool inserted = rooms.put(17, "Math Center");

    std::cout << "New entry inserted: " << inserted << '\n';

    // Test 6: Verify that the existing key now contains the updated value.
    result = rooms.find(17);

    std::cout << "Updated room 17: " << result.value() << '\n';

    // Test 7: Verify that updating an entry does not increase the dictionary size.
    std::cout << "# of entries after update: " << rooms.size() << '\n';

    // Test 8: Delete an existing key and verify that deletion succeeds.
    bool erased = rooms.erase(17);

    std::cout << "Room 17 erased: " << erased << '\n';

    // Test 9: Verify that deleting an entry decreases the dictionary size.
    std::cout << "# of entries after deletion: " << rooms.size() << '\n';

    // Test 10: Verify that the deleted key can no longer be found.
    result = rooms.find(17);

    if (!result.has_value())
    {
        std::cout << "Room 17 was not found after deletion.\n";
    }

    // Test 11: Verify that deleting one entry does not remove other entries that share the same bucket.
    result = rooms.find(10);

    if (result.has_value())
    {
        std::cout << "Room 10: " << result.value() << '\n';
    }

    result = rooms.find(24);

    if (result.has_value())
    {
        std::cout << "Room 24: " << result.value() << '\n';
    }

    return 0;
}