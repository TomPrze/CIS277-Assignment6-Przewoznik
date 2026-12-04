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

## Analysis Questions
### 1. 

### 2.

### 3.

### 4.

## AI Use

