
#include <iostream>
#include <string>
#include <stdexcept>
using namespace std;

// PART A - SEARCHING

int seqSearch(const int list[], int length, int item, int& comparisons) {
    comparisons = 0;
    for (int i = 0; i < length; i++) {
        comparisons++;
        if (list[i] == item) {
            return i;
        }
    }
    return -1;
}

int binarySearch(const int list[], int length, int item, int& comparisons) {
    comparisons = 0;
    int first = 0;
    int last = length - 1;

    while (first <= last) {
        int mid = (first + last) / 2;
        comparisons++;

        if (list[mid] == item) {
            return mid;
        }
        else if (list[mid] > item) {
            last = mid - 1;
        }
        else {
            first = mid + 1;
        }
    }
    return -1;
}

int interpolationSearch(const int list[], int length, int item, int& comparisons) {
    comparisons = 0;
    int low = 0;
    int high = length - 1;

    while (low <= high && item >= list[low] && item <= list[high]) {
        int pos;

        if (list[low] == list[high]) {
            pos = low;
        }
        else {
            pos = low + static_cast<long long>(item - list[low]) *
                (high - low) / (list[high] - list[low]);
        }

        comparisons++;

        if (list[pos] == item) {
            return pos;
        }
        else if (list[pos] < item) {
            low = pos + 1;
        }
        else {
            high = pos - 1;
        }
    }
    return -1;
}

// PART B - HASHING

const int EMPTY = -1;

class hashTable {
public:
    hashTable(int size = 13);
    ~hashTable();

    hashTable(const hashTable&) = delete;
    hashTable& operator=(const hashTable&) = delete;

    int hashFunction(int key) const {
        return key % HTSize;
    }

    int size() const {
        return length;
    }

    bool isFull() const {
        return length == HTSize;
    }

    void print() const;
    void insert(int key);
    int search(int key) const;

protected:
    int HTSize;
    int length;
    int* table;
};

hashTable::hashTable(int size) {
    HTSize = (size > 0) ? size : 13;
    length = 0;
    table = new int[HTSize];

    for (int i = 0; i < HTSize; i++) {
        table[i] = EMPTY;
    }
}

hashTable::~hashTable() {
    delete[] table;
}

void hashTable::print() const {
    for (int i = 0; i < HTSize; i++) {
        cout << "[" << i << "] ";

        if (table[i] == EMPTY)
            cout << "-";
        else
            cout << table[i];

        cout << "   ";
    }
    cout << endl;
}

void hashTable::insert(int key) {
    if (isFull()) {
        return;
    }

    int index = hashFunction(key);
    int probed = 0;

    while (table[index] != EMPTY && probed < HTSize) {
        if (table[index] == key) {
            return;
        }

        index = (index + 1) % HTSize;
        probed++;
    }

    if (probed == HTSize) {
        return;
    }

    table[index] = key;
    length++;
}

int hashTable::search(int key) const {
    int index = hashFunction(key);

    for (int count = 0; count < HTSize; count++) {
        if (table[index] == EMPTY) {
            return -1;
        }

        if (table[index] == key) {
            return index;
        }

        index = (index + 1) % HTSize;
    }

    return -1;
}

// CHAINING

struct nodeType {
    int info;
    nodeType* link;
};

class chainHashTable {
public:
    chainHashTable(int size = 7);
    ~chainHashTable();

    chainHashTable(const chainHashTable&) = delete;
    chainHashTable& operator=(const chainHashTable&) = delete;

    int hashFunction(int key) const {
        return key % HTSize;
    }

    int size() const {
        return length;
    }

    void print() const;
    void insert(int key);
    bool search(int key) const;

protected:
    int HTSize;
    int length;
    nodeType** table;
};

chainHashTable::chainHashTable(int size) {
    HTSize = (size > 0) ? size : 7;
    length = 0;

    table = new nodeType*[HTSize];

    for (int i = 0; i < HTSize; i++) {
        table[i] = nullptr;
    }
}

chainHashTable::~chainHashTable() {
    for (int i = 0; i < HTSize; i++) {
        nodeType* current = table[i];

        while (current != nullptr) {
            nodeType* temp = current;
            current = current->link;
            delete temp;
        }
    }

    delete[] table;
}

void chainHashTable::print() const {
    for (int i = 0; i < HTSize; i++) {
        cout << "[" << i << "]: ";

        for (nodeType* p = table[i]; p != nullptr; p = p->link) {
            cout << p->info << " -> ";
        }

        cout << "nullptr" << endl;
    }
}

void chainHashTable::insert(int key) {
    int index = hashFunction(key);

    for (nodeType* curr = table[index]; curr != nullptr; curr = curr->link) {
        if (curr->info == key) {
            return;
        }
    }

    nodeType* newNode = new nodeType;
    newNode->info = key;
    newNode->link = table[index];

    table[index] = newNode;
    length++;
}

bool chainHashTable::search(int key) const {
    int index = hashFunction(key);

    for (nodeType* curr = table[index]; curr != nullptr; curr = curr->link) {
        if (curr->info == key) {
            return true;
        }
    }

    return false;
}
