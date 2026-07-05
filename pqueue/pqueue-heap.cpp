/*************************************************************
 * File: pqueue-heap.cpp
 *
 * Implementation file for the HeapPriorityQueue
 * class.
 */
 
#include "pqueue-heap.h"
#include "error.h"

static const int INITIAL_CAPACITY = 8;


HeapPriorityQueue::HeapPriorityQueue() {
	count = 0;
	capacity = INITIAL_CAPACITY;
	heap = new string[capacity];
}

HeapPriorityQueue::~HeapPriorityQueue() {
	delete[] heap;
}

int HeapPriorityQueue::size() {
	
	return count;
}

bool HeapPriorityQueue::isEmpty() {
	
	return count == 0;
}

void HeapPriorityQueue::enqueue(string value) {
	if (count == capacity - 1) {
		expand();
	}
	count++;
	heap[count] = value;
	bubbleUp(count);
}

string HeapPriorityQueue::peek() {
	if (isEmpty()) error("is empty!!!");
	return heap[1];
}

string HeapPriorityQueue::dequeueMin() {
	if (isEmpty()) error("is empty!!!");
	string min = peek();
	heap[1] = heap[count];
	count--;
	bubbleDown(1);
	return min;
}

void HeapPriorityQueue::expand() {
	string *bla = heap;
	capacity *= 2;
	heap = new string[capacity];
	for (int i = 1; i <= count; i++) {
		heap[i] = bla[i];
	}
	delete[] bla;
}

void HeapPriorityQueue::bubbleDown(int n) {
	int left= 2 * n;
	int right = 2 * n + 1;

	if (left <=count && right <= count) {
		int min;
		if (heap[left] < heap[right]) min = left;
		else min = right;

		if (heap[n] > heap[min]) {
			swap(heap[n], heap[min]);
			bubbleDown(min);
		}
	}

	if (left <= count) {
		if (heap[n] > heap[left]) swap(heap[n], heap[left]);
	}
}

void HeapPriorityQueue::bubbleUp(int n) {
	if (n <= 1) return;

	int parent = n / 2;

	if (heap[parent] > heap[n]) {
		swap(heap[parent], heap[n]);
		bubbleUp(parent);
	}


}
