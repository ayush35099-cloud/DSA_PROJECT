#include "MinHeap.h"
#include "Utilities.h"
#include <iomanip>
#include <cmath>

MinHeap::MinHeap() : currentSize(0) {
    for (int i = 0; i < MAX_HEAP_CAPACITY; ++i) {
        heapArray[i] = nullptr;
    }
}

void MinHeap::swapNodes(int i, int j) {
    Train* temp = heapArray[i];
    heapArray[i] = heapArray[j];
    heapArray[j] = temp;

    if (heapArray[i] != nullptr) {
        heapArray[i]->heapIndex = i;
    }
    if (heapArray[j] != nullptr) {
        heapArray[j]->heapIndex = j;
    }
}

bool MinHeap::isHigherPriority(const Train* a, const Train* b) const {
    if (a == nullptr) return false;
    if (b == nullptr) return true;

    // Rule 1: Lower priority level number means higher scheduling importance
    if (a->priorityLevel != b->priorityLevel) {
        return a->priorityLevel < b->priorityLevel;
    }

    // Rule 2: Earlier scheduled arrival time comes first
    if (a->arrivalMinutes != b->arrivalMinutes) {
        return a->arrivalMinutes < b->arrivalMinutes;
    }

    // Rule 3: Deterministic tie-breaker using lower train number
    return a->trainNumber < b->trainNumber;
}

void MinHeap::heapifyUp(int index) {
    while (index > 0 && isHigherPriority(heapArray[index], heapArray[parent(index)])) {
        swapNodes(index, parent(index));
        index = parent(index);
    }
}

void MinHeap::heapifyDown(int index) {
    int smallest = index;
    int left = leftChild(index);
    int right = rightChild(index);

    if (left < currentSize && isHigherPriority(heapArray[left], heapArray[smallest])) {
        smallest = left;
    }

    if (right < currentSize && isHigherPriority(heapArray[right], heapArray[smallest])) {
        smallest = right;
    }

    if (smallest != index) {
        swapNodes(index, smallest);
        heapifyDown(smallest);
    }
}

bool MinHeap::insert(Train* train) {
    if (train == nullptr) return false;
    if (isFull()) return false;

    int index = currentSize;
    heapArray[index] = train;
    train->heapIndex = index;
    currentSize++;

    heapifyUp(index);
    return true;
}

Train* MinHeap::extractMin() {
    if (isEmpty()) return nullptr;

    Train* root = heapArray[0];
    root->heapIndex = -1;

    currentSize--;
    if (currentSize > 0) {
        heapArray[0] = heapArray[currentSize];
        heapArray[0]->heapIndex = 0;
        heapArray[currentSize] = nullptr;
        heapifyDown(0);
    } else {
        heapArray[0] = nullptr;
    }

    return root;
}

Train* MinHeap::peek() const {
    if (isEmpty()) return nullptr;
    return heapArray[0];
}

int MinHeap::search(int trainNumber) const {
    for (int i = 0; i < currentSize; ++i) {
        if (heapArray[i] != nullptr && heapArray[i]->trainNumber == trainNumber) {
            return i;
        }
    }
    return -1;
}

bool MinHeap::removeAt(int index) {
    if (index < 0 || index >= currentSize) return false;

    Train* target = heapArray[index];
    target->heapIndex = -1;

    currentSize--;
    if (index == currentSize) {
        // Last element removed directly
        heapArray[currentSize] = nullptr;
        return true;
    }

    // Replace with last element and restore heap invariant
    heapArray[index] = heapArray[currentSize];
    heapArray[index]->heapIndex = index;
    heapArray[currentSize] = nullptr;

    updatePriority(index);
    return true;
}

bool MinHeap::updatePriority(int index) {
    if (index < 0 || index >= currentSize) return false;

    if (index > 0 && isHigherPriority(heapArray[index], heapArray[parent(index)])) {
        heapifyUp(index);
    } else {
        heapifyDown(index);
    }
    return true;
}

void MinHeap::displayHeap() const {
    if (isEmpty()) {
        std::cout << "  [INFO] Min-Heap is currently empty. No trains waiting.\n";
        return;
    }

    std::cout << "\n=== MIN-HEAP ARRAY REPRESENTATION (Priority Queue) ===\n";
    std::cout << "Total Queued Trains: " << currentSize << " / " << MAX_HEAP_CAPACITY << "\n\n";

    std::cout << std::left
              << std::setw(6)  << "Idx"
              << std::setw(10) << "Train No"
              << std::setw(24) << "Train Name"
              << std::setw(18) << "Priority"
              << std::setw(12) << "Arr. Time"
              << std::setw(12) << "Dep. Time"
              << std::setw(10) << "Parent"
              << std::setw(8)  << "Left"
              << std::setw(8)  << "Right"
              << "\n";
    Utils::printDivider('-', 98);

    for (int i = 0; i < currentSize; ++i) {
        const Train* t = heapArray[i];
        int p = (i == 0) ? -1 : parent(i);
        int l = leftChild(i);
        int r = rightChild(i);

        std::string pStr = (p == -1) ? "ROOT" : "[" + std::to_string(p) + "]";
        std::string lStr = (l < currentSize) ? "[" + std::to_string(l) + "]" : "-";
        std::string rStr = (r < currentSize) ? "[" + std::to_string(r) + "]" : "-";

        std::cout << std::left
                  << std::setw(6)  << ("[" + std::to_string(i) + "]")
                  << std::setw(10) << t->trainNumber
                  << std::setw(24) << (t->trainName.length() > 22 ? t->trainName.substr(0, 20) + ".." : t->trainName)
                  << std::setw(18) << t->getPriorityString()
                  << std::setw(12) << t->scheduledArrivalTime
                  << std::setw(12) << t->expectedDepartureTime
                  << std::setw(10) << pStr
                  << std::setw(8)  << lStr
                  << std::setw(8)  << rStr
                  << "\n";
    }
    Utils::printDivider('-', 98);
}

void MinHeap::displayTreeStructure() const {
    if (isEmpty()) {
        std::cout << "  [INFO] Min-Heap is empty. No tree to display.\n";
        return;
    }

    std::cout << "\n=== MIN-HEAP COMPLETE BINARY TREE VISUALIZATION ===\n";
    int level = 0;
    int itemsInLevel = 1;
    int itemsPrintedInLevel = 0;

    std::cout << "Level 0 (Root): ";
    for (int i = 0; i < currentSize; ++i) {
        const Train* t = heapArray[i];
        std::cout << "[#" << t->trainNumber << " | P" << t->priorityLevel << " @" << t->scheduledArrivalTime << "] ";
        itemsPrintedInLevel++;

        if (itemsPrintedInLevel == itemsInLevel && i + 1 < currentSize) {
            level++;
            itemsInLevel *= 2;
            itemsPrintedInLevel = 0;
            std::cout << "\nLevel " << level << ": ";
        }
    }
    std::cout << "\n\n";

    std::cout << "Tree Parent-Child Linkage:\n";
    for (int i = 0; i < currentSize; ++i) {
        const Train* t = heapArray[i];
        std::cout << "  Node [" << i << "] Train #" << t->trainNumber << " (" << t->trainName << ")\n";
        int l = leftChild(i);
        int r = rightChild(i);
        if (l < currentSize) {
            std::cout << "     |-- Left Child  [" << l << "]: Train #" << heapArray[l]->trainNumber
                      << " (P" << heapArray[l]->priorityLevel << ", " << heapArray[l]->scheduledArrivalTime << ")\n";
        }
        if (r < currentSize) {
            std::cout << "     \\-- Right Child [" << r << "]: Train #" << heapArray[r]->trainNumber
                      << " (P" << heapArray[r]->priorityLevel << ", " << heapArray[r]->scheduledArrivalTime << ")\n";
        }
    }
    std::cout << "\n";
}

void MinHeap::clear() {
    for (int i = 0; i < currentSize; ++i) {
        if (heapArray[i] != nullptr) {
            heapArray[i]->heapIndex = -1;
            heapArray[i] = nullptr;
        }
    }
    currentSize = 0;
}
