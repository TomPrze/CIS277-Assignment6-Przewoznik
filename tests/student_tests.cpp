#include "../RoomDictionary.h"
#include <iostream>
#include <optional>
#include <string>
#include <cassert>

int main()
{
    // Test 1: Verify that a new dictionary is empty.
    RoomDictionary rooms;

    assert(rooms.size() == 0);
    assert(rooms.bucketCount() == 7);

    std::cout << "Test 1 passed: Empty dictionary.\n";

    // Test 2: Verify that finding and deleting a missing key fail.
    assert(!rooms.find(42).has_value());
    assert(!rooms.erase(42));
    assert(rooms.size() == 0);

    std::cout << "Test 2 passed: Missing lookup and deletion.\n";

    // Test 3: Verify that deleting an entry preserves other entries
    // in the same bucket.
    RoomDictionary collisions(3);

    assert(collisions.put(2, "Library"));
    assert(collisions.put(5, "Tutoring"));
    assert(collisions.put(8, "Cafeteria"));

    assert(collisions.size() == 3);
    assert(collisions.erase(5));

    assert(!collisions.find(5).has_value());
    assert(collisions.find(2).value() == "Library");
    assert(collisions.find(8).value() == "Cafeteria");
    assert(collisions.size() == 2);
    assert(collisions.bucketCount() == 3);

    std::cout << "Test 3 passed: Collision handling and deletion.\n";

    // Test 4: Verify that key 0 is valid.
    RoomDictionary zeroKey;

    assert(zeroKey.put(0, "Main Office"));
    assert(zeroKey.find(0).value() == "Main Office");
    assert(zeroKey.size() == 1);

    std::cout << "Test 4 passed: Key 0.\n";

    // Test 5: Verify that an empty string is a valid value.
    RoomDictionary emptyValue;

    assert(emptyValue.put(10, ""));
    assert(emptyValue.find(10).has_value());
    assert(emptyValue.find(10).value().empty());
    assert(emptyValue.size() == 1);

    std::cout << "Test 5 passed: Empty-string value.\n";

    // Test 6: Changed-input case.
    // With four buckets, keys 1 and 5 map to the same bucket.
    // Both should be stored and retrievable independently.
    RoomDictionary changedInput(4);

    assert(changedInput.put(1, "Science Building"));
    assert(changedInput.put(5, "Arts Building"));

    assert(changedInput.find(1).value() == "Science Building");
    assert(changedInput.find(5).value() == "Arts Building");
    assert(changedInput.size() == 2);

    std::cout << "Test 6 passed: Changed input with four buckets.\n";

    std::cout << "\nAll student tests passed.\n";

    return 0;
}
