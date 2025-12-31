# LRU Cache Implementation in C++

A production-quality, interactive Least Recently Used (LRU) Cache implementation designed for interview demonstration and architectural review.

## Overview

This project implements a fixed-size cache that automatically evicts the least recently used item when the capacity is reached. It uses an **O(1)** time complexity approach for both `get` and `put` operations, utilizing a combination of a Hash Map and a Doubly Linked List.

## Features

- **Constant Time Complexity**: $O(1)$ for lookup and insertion.
- **Interactive CLI**: Dynamic user input for testing cache behavior.
- **Memory Efficient**: Custom linked list implementation prevents overhead from standard library containers.
- **Metrics Tracking**: Monitors hits, misses, and eviction counts.
- **Memory Safety**: clean generic RAII-style cleanup to prevent memory leaks.

## Architecture

The system uses a composite data structure:
1.  **Hash Map (`std::unordered_map`)**: Stores `key -> Node*` pointers for instant access.
2.  **Doubly Linked List (DLL)**: Maintains the order of elements based on usage usage.
    *   **Head**: Most Recently Used (MRU)
    *   **Tail**: Least Recently Used (LRU)

```text
       [Hash Map]
      +-----------+
Key 1 |  Node* A  |-----> [Node A] <-> [Node B] <-> ...
Key 2 |  Node* B  |         ^            ^
      +-----------+         |            |
                         MRU (Head)   LRU (Tail)
```

### Node Structure
```cpp
struct Node {
    int key;    // Stored to remove from map during eviction
    int value;
    Node* prev;
    Node* next;
};
```

## Algorithm

### `get(key)`
1.  Check if `key` exists in Map.
2.  If **Found**:
    *   Detach node from current position.
    *   Move node to the **Head** (MRU).
    *   Return value.
3.  If **Not Found**:
    *   Return -1.

### `put(key, value)`
1.  If `key` **exists**:
    *   Update value.
    *   Move node to **Head** (MRU).
2.  If `key` does **not exist**:
    *   Create new Node.
    *   Add to **Head**.
    *   Add to Map.
    *   **Capacity Check**: If size > capacity, remove node at **Tail**, delete from Map, and delete memory.

## Getting Started

### Prerequisites
- C++17 compatible compiler (g++, clang++, MSVC)
- Make (optional, dependent on setup)

### Build
navigate to the project root:

```bash
g++ -std=c++17 src/lru_cache.cpp -o lru_cache
```

### Run
```bash
./lru_cache
```

## Interactive usage

Upon running, enter the cache capacity. Then use the following commands:

- `PUT <key> <value>`: Insert or update a key.
- `GET <key>`: Retrieve a value.
- `STATS`: View cache metrics.
- `EXIT`: Quit the program.

**Example Session**:
```text
Enter cache capacity: 2

> PUT 1 10
Inserted key 1

> PUT 2 20
Inserted key 2

> GET 1
Value: 10
(Key 1 is now MRU, Key 2 is LRU)

> PUT 3 30
Evicted LRU node
Inserted key 3
(Key 2 was evicted)

> STATS
Hits: 1 | Misses: 0 | Evictions: 1
```

## Complexity Analysis

| Operation | Time | Space |
| :--- | :--- | :--- |
| **Get** | $O(1)$ | - |
| **Put** | $O(1)$ | $O(1)$ |
| **Space** | - | $O(C)$ |
*(C = Capacity)*

## Future Improvements for Production

1.  **Thread Safety**: Add `std::mutex` or `std::shared_mutex` to protect shared data structures in concurrent environments.
2.  **Generics**: Convert to `template <typename K, typename V>` to support arbitrary data types.
3.  **TTL (Time To Live)**: Add an expiration timestamp to nodes and lazy-evict expired items on access.
