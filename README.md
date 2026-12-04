## Student
Tomasz Przewoznik

## Design
This program will use a hash table to store room IDs and their location names. It will use 7 buckets by default and separate chaining to handle collisions.

My initial plan is:
- **Bucket Selection:** Use key % bucketCount() to determine which bucket an entry belongs in.
- **Collisions:** If different keys map to the same bucket, store both entries in that bucket's vector.
- **Repeated Keys:** If a key already exists, replace its value instead of adding another entry.
- **Finding Entries:** Search the bucket for the given key. Return its value if found, or `std::nullopt` if it is missing.
- **Updating Entries:** Replace the value of an existing key without changing the total entry count.
- **Deleting Entries:** Remove only the matching key-value pair, leaving other entries in the bucket untouched.
- **Entry Count:** Increase the count when a new key is added and decrease it when a key is successfully deleted. Updating an existing key or deleting a missing key does not change the count.

## Predictions:
Initial Buckets
```
Library:      10 % 7 = 3
Tutoring:     17 % 7 = 3
Cafeteria:    11 % 7 = 4
Computer Lab: 24 % 7 = 3


Bucket	      Contents
0	      Empty
1	      Empty
2	      Empty
3	      (10, Library), (17, Tutoring), (24, Computer Lab)
4	      (11, Cafeteria)
5	      Empty
6	      Empty
```
After update to key 17
```
Bucket	      Contents
0	      Empty
1	      Empty
2	      Empty
3	      (10, Library), (17, Math Center), (24, Computer Lab)
4	      (11, Cafeteria)
5	      Empty
6	      Empty
```
After deleting key 17
```
Bucket	      Contents
0	      Empty
1	      Empty
2	      Empty
3	      (10, Library), (24, Computer Lab)
4	      (11, Cafeteria)
5	      Empty
6	      Empty
```


## How to Compile
A C++23-compatible compiler is required.

To compile main:
```sh
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDictionary.cpp -o room_directory
```
To compile the tests:
```sh
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp RoomDictionary.cpp -o student_tests
```

## How to Run
A C++23-compatible compiler is required.

To run main:
```sh
./room_directory
```
To run the tests:
```sh
./student_tests
```

To run the validator:
```sh
python validate.py
```

## Tests and Results
### Student Tests

All six student tests passed.

| Test | Description | Result |
|---|---|---|
| 1 | Verify that a new dictionary is empty. | Passed |
| 2 | Check lookup and deletion of a missing key. | Passed |
| 3 | Insert colliding keys and delete one while preserving the others. | Passed |
| 4 | Verify that key `0` is valid. | Passed |
| 5 | Verify that an empty string is a valid value. | Passed |
| 6 | Test collision handling with a custom bucket count of four. | Passed |

Overall Student Test Result: 6/6 tests passed.

## Analysis Questions
### 1. 
10, 17, and 24 collide. Their hash calculations can be found earlier in the Predicitons section of this README.md. A collision happens when two different keys map to the same bucket, so both entries are stored in the same vector. Inserting the same key again is different because the existing value is updated rather than adding an additional entry.

### 2.
When deleting key 17, the erase() function searches the bucket containing that key. Once it finds the matching entry, buckets_[index].erase(it) removes only that entry from the bucket's vector. The other entries, keys 10 and 24, remain in the vector. The entry count is then decreased by one.

### 3.
Key 10: 10 % 7 = 3, placed in slot 3.

Key 17: 17 % 7 = 3, slot 3 is occupied, so it is placed in slot 4.

Key 11: 11 % 7 = 4, slot 4 is occupied, so it is placed in slot 5.

Key 24: 24 % 7 = 3, slots 3, 4, and 5 are occupied, so it is placed in slot 6.

After deleting key 17, slot 4 is marked as a tombstone rather than empty.

When looking up key 24, the search checks slots 3, 4, 5, and 6. It continues past the tombstone because the key may have been placed farther down the probing sequence. It finds key 24 in slot 6.

### 4.
The load factor:
```
alpha = 4 / 7 = 0.57
```
put(), find(), and erase() expected time complexity: O(1). 

In the worst case, if all keys map to the same bucket, these operations take O(n) because the bucket may need to be searched through all its entries.

Since this implementation has a fixed number of buckets and does not resize, the load factor increases as more entries are added. This can cause operations to become slower as buckets contain more entries.

The size() and bucketCount() operations both take O(1) time because they return stored values directly.

The table requires O(n + m) space, where n is the number of entries and m is the number of buckets.

## AI Use
ChatGPT was used to help create the main and test code, for help answering the analysis questions, and for error fixing. It was also used to figure out what loop to use for the erase() function in addition to formatting the test results.
