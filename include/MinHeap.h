#ifndef MINHEAP_H
#define MINHEAP_H

#include "Train.h"
#include <iostream>

/**
 * @brief Manually implemented custom Min-Heap for train scheduling.
 *
 * Implements a complete binary tree using a contiguous fixed-size array.
 * Nodes represent pointers to Train objects stored in the master TrainRegistry.
 *
 * Priority is strictly ordered as:
 *   1. Priority Level (smaller number = higher operational priority: 1=Emergency, 5=Freight)
 *   2. Scheduled Arrival Time (earlier arrival = higher priority)
 *   3. Train Number (lower numeric ID = deterministic tie-breaker)
 */
class MinHeap {
public:
    static const int MAX_HEAP_CAPACITY = 250;

private:
    Train* heapArray[MAX_HEAP_CAPACITY];    ///< Contiguous array holding pointers to queued trains
    int currentSize;                        ///< Number of elements currently in the heap

    /**
     * @brief Computes index of parent node in zero-indexed array.
     */
    int parent(int index) const { return (index - 1) / 2; }

    /**
     * @brief Computes index of left child node.
     */
    int leftChild(int index) const { return 2 * index + 1; }

    /**
     * @brief Computes index of right child node.
     */
    int rightChild(int index) const { return 2 * index + 2; }

    /**
     * @brief Swaps two elements in the heap array and updates their internal heapIndex tracker.
     */
    void swapNodes(int i, int j);

public:
    /**
     * @brief Constructor initializing an empty heap.
     */
    MinHeap();

    /**
     * @brief Destructor. Does not delete trains (TrainRegistry manages lifetime).
     */
    ~MinHeap() = default;

    /**
     * @brief Priority comparator determining if train 'a' precedes train 'b' in the Min-Heap.
     * @return true if 'a' has higher scheduling priority than 'b'.
     */
    bool isHigherPriority(const Train* a, const Train* b) const;

    /**
     * @brief Restores heap property upward from the given index (Bubble-Up).
     * Time Complexity: O(log n).
     */
    void heapifyUp(int index);

    /**
     * @brief Restores heap property downward from the given index (Bubble-Down / Sift-Down).
     * Time Complexity: O(log n).
     */
    void heapifyDown(int index);

    /**
     * @brief Inserts a train into the Min-Heap.
     * @param train Pointer to the train record in TrainRegistry.
     * @return true if successfully inserted, false if heap is full or train is null.
     * Time Complexity: O(log n).
     */
    bool insert(Train* train);

    /**
     * @brief Extracts and returns the highest-priority train from the root of the Min-Heap.
     * @return Pointer to highest priority train, or nullptr if heap is empty.
     * Time Complexity: O(log n).
     */
    Train* extractMin();

    /**
     * @brief Inspects the highest-priority train without removing it.
     * @return Pointer to root train, or nullptr if heap is empty.
     * Time Complexity: O(1).
     */
    Train* peek() const;

    /**
     * @brief Searches for a train in the heap by its train number.
     * @param trainNumber Target train number.
     * @return Array index in the heap if found, or -1 if not found.
     * Time Complexity: O(n).
     */
    int search(int trainNumber) const;

    /**
     * @brief Removes an element at a specific index from the heap.
     * @param index Valid index within [0, currentSize - 1].
     * @return true if removed successfully, false if index invalid.
     * Time Complexity: O(log n).
     */
    bool removeAt(int index);

    /**
     * @brief Re-evaluates and repositions a train whose priority or arrival time has changed.
     * Checks both upward and downward adjustments.
     * @param index Index of the modified train in the heap array.
     * @return true if adjusted, false if index invalid.
     * Time Complexity: O(log n).
     */
    bool updatePriority(int index);

    /**
     * @brief Prints tabular contents of the Min-Heap in array order.
     */
    void displayHeap() const;

    /**
     * @brief Visualizes the binary heap as a hierarchical tree level-by-level.
     */
    void displayTreeStructure() const;

    /**
     * @brief Checks if heap has no elements.
     * Time Complexity: O(1).
     */
    bool isEmpty() const { return currentSize == 0; }

    /**
     * @brief Checks if heap has reached maximum capacity.
     * Time Complexity: O(1).
     */
    bool isFull() const { return currentSize >= MAX_HEAP_CAPACITY; }

    /**
     * @brief Returns current number of elements in the heap.
     * Time Complexity: O(1).
     */
    int size() const { return currentSize; }

    /**
     * @brief Resets the heap to empty state.
     */
    void clear();

    /**
     * @brief Direct array access for inspection or report generation (read-only).
     */
    const Train* getAt(int index) const {
        if (index >= 0 && index < currentSize) return heapArray[index];
        return nullptr;
    }
};

#endif // MINHEAP_H
