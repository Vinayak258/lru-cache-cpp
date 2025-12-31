#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

// Node structure for Doubly Linked List
struct Node
{
  int key;
  int value;
  Node *prev;
  Node *next;

  Node(int k, int v) : key(k), value(v), prev(nullptr), next(nullptr) {}
};

class LRUCache
{
private:
  int capacity;
  int currentSize;

  // Dummy nodes to simplify boundary conditions
  Node *dummyHead;
  Node *dummyTail;

  // Hash map for O(1) access
  unordered_map<int, Node *> cacheMap;

  // Metrics
  size_t cacheHits;
  size_t cacheMisses;
  size_t evictionCount;

  // --- Helper Methods ---

  // Adds a node right after the dummyHead (MRU position)
  void addToHead(Node *node)
  {
    node->prev = dummyHead;
    node->next = dummyHead->next;
    dummyHead->next->prev = node;
    dummyHead->next = node;
  }

  // Removes a node from the linked list (does not delete memory)
  void removeNode(Node *node)
  {
    Node *prevNode = node->prev;
    Node *nextNode = node->next;
    prevNode->next = nextNode;
    nextNode->prev = prevNode;
  }

  // Moves an existing node to the head (MRU)
  void moveToHead(Node *node)
  {
    removeNode(node);
    addToHead(node);
  }

  // Evicts the least recently used node (node before dummyTail)
  void evictTail()
  {
    Node *tailNode = dummyTail->prev;
    if (tailNode == dummyHead)
      return; // Empty list check

    removeNode(tailNode);
    cacheMap.erase(tailNode->key);
    delete tailNode;

    currentSize--;
    evictionCount++;
  }

public:
  LRUCache(int cap)
      : capacity(cap), currentSize(0), cacheHits(0), cacheMisses(0),
        evictionCount(0)
  {
    dummyHead = new Node(-1, -1);
    dummyTail = new Node(-1, -1);
    dummyHead->next = dummyTail;
    dummyTail->prev = dummyHead;
  }

  ~LRUCache()
  {
    Node *curr = dummyHead;
    while (curr)
    {
      Node *temp = curr;
      curr = curr->next;
      delete temp;
    }
  }

  int get(int key)
  {
    if (cacheMap.find(key) == cacheMap.end())
    {
      cacheMisses++;
      return -1;
    }

    Node *node = cacheMap[key];
    moveToHead(node);
    cacheHits++;
    return node->value;
  }

  void put(int key, int value)
  {
    if (capacity <= 0)
      return;

    if (cacheMap.find(key) != cacheMap.end())
    {
      // Key exists: update value and move to head
      Node *node = cacheMap[key];
      node->value = value;
      moveToHead(node);
      cout << "Updated key " << key << endl;
    }
    else
    {
      // New key
      if (currentSize >= capacity)
      {
        evictTail();
        cout << "Evicted LRU node" << endl;
      }
      Node *newNode = new Node(key, value);
      addToHead(newNode);
      cacheMap[key] = newNode;
      currentSize++;
      cout << "Inserted key " << key << endl;
    }
  }

  void printStats() const
  {
    cout << "Hits: " << cacheHits << " | Misses: " << cacheMisses
         << " | Evictions: " << evictionCount << endl;
  }
};

int main()
{
  int capacity;
  cout << "Enter cache capacity: ";
  if (!(cin >> capacity))
  {
    cout << "Invalid capacity input." << endl;
    return 1;
  }

  LRUCache cache(capacity);
  string command;

  cout << "\nCommands:\n"
       << "PUT <key> <value>\n"
       << "GET <key>\n"
       << "STATS\n"
       << "EXIT\n"
       << endl;

  while (true)
  {
    cout << "> ";
    cin >> command;

    if (command == "EXIT")
    {
      cout << "Exiting..." << endl;
      break;
    }
    else if (command == "PUT")
    {
      int key, value;
      if (cin >> key >> value)
      {
        cache.put(key, value);
      }
      else
      {
        cout << "Invalid PUT arguments." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
      }
    }
    else if (command == "GET")
    {
      int key;
      if (cin >> key)
      {
        int val = cache.get(key);
        if (val != -1)
        {
          cout << "Value: " << val << endl;
        }
        else
        {
          cout << "Key not found." << endl;
        }
      }
      else
      {
        cout << "Invalid GET arguments." << endl;
        cin.clear();
        cin.ignore(10000, '\n');
      }
    }
    else if (command == "STATS")
    {
      cache.printStats();
    }
    else
    {
      cout << "Unknown command." << endl;
      // Clear rest of the line if garbage was entered
      cin.ignore(10000, '\n');
    }
  }

  return 0;
}
