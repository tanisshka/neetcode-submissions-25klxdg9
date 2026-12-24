#include <bits/stdc++.h>
using namespace std;

struct Node {
    Node* prev;
    int key;
    int value;
    Node* next;

    Node(int key, int value) {
        this->key = key;
        this->value = value;
        prev = next = nullptr;
    }
};

class LRUCache {
private:
    Node* head;
    Node* tail;

    unordered_map<int, Node*> m;
    int limit;

    void addNode(Node* newNode) {
        newNode->prev = head;
        newNode->next = head->next;

        head->next->prev = newNode;
        head->next = newNode;
    }

    void delNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

public:
    LRUCache(int capacity) {
        limit = capacity;

        head = new Node(-1, -1);
        tail = new Node(-1, -1);

        head->next = tail;
        tail->prev = head;
    }

    int get(int key) {
        if (m.find(key) == m.end()) {
            return -1;
        }

        Node* p = m[key];

        delNode(p);
        addNode(p);

        return p->value;
    }

    void put(int key, int value) {

        // Key already exists
        if (m.find(key) != m.end()) {
            Node* p = m[key];

            p->value = value;

            delNode(p);
            addNode(p);

            return;
        }

        // Handle zero capacity
        if (limit == 0) {
            return;
        }

        // Cache is full
        if (m.size() == limit) {
            Node* lru = tail->prev;

            m.erase(lru->key);
            delNode(lru);

            delete lru;
        }

        // Insert new node
        Node* newNode = new Node(key, value);

        addNode(newNode);
        m[key] = newNode;
    }
};
