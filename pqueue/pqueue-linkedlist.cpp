/*************************************************************
 * File: pqueue-linkedlist.cpp
 *
 * Implementation file for the LinkedListPriorityQueue
 * class.
 */
 
#include "pqueue-linkedlist.h"
#include "error.h"

LinkedListPriorityQueue::LinkedListPriorityQueue() {
	head = NULL;
	count = 0;
}

LinkedListPriorityQueue::~LinkedListPriorityQueue() {

	Cell* temp = head;

	while (temp != NULL) {
		Cell* copy = temp;
		temp = temp->next;
		delete copy;
	}
}

int LinkedListPriorityQueue::size() {
	
	return count;
}

bool LinkedListPriorityQueue::isEmpty() {
	
	return count == 0;
}

void LinkedListPriorityQueue::enqueue(string value) {
	Cell* newCell = new Cell;
	newCell->value = value;
	newCell->next = NULL;

	

	Cell* curr = head;
	Cell* last = NULL;
	while (curr != NULL && curr->value < value) {
		last = curr;
		curr = curr->next;
	
	}
	newCell->next = curr;
	if (last == NULL) {
		head = newCell;
	}
	else {
		last->next = newCell;
	}
	count++;
}

string LinkedListPriorityQueue::peek() {
	if (isEmpty()) {
		error("is empty!!!");
	}
	return head->value;
}

string LinkedListPriorityQueue::dequeueMin() {
	if (isEmpty()) error("is Empty!!!");
	Cell* cell = head;
	head = head->next;
	string ans = cell->value;
	delete cell;
	count--;
	return ans;
}

