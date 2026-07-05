/*************************************************************
 * File: pqueue-doublylinkedlist.cpp
 *
 * Implementation file for the DoublyLinkedListPriorityQueue
 * class.
 */
 
#include "pqueue-doublylinkedlist.h"
#include "error.h"

DoublyLinkedListPriorityQueue::DoublyLinkedListPriorityQueue() {
	head = NULL;
    count = 0;
}

DoublyLinkedListPriorityQueue::~DoublyLinkedListPriorityQueue() {
	Cell* tmp;
	while (head != NULL) {
		tmp = head;
		head = head->next;
		delete tmp;
	}
}

int DoublyLinkedListPriorityQueue::size() {
	
	return count;
}

bool DoublyLinkedListPriorityQueue::isEmpty() {
	
	return count == 0;
}

void DoublyLinkedListPriorityQueue::enqueue(string value) {
	Cell* cell = new Cell;
	cell->value = value;
	cell->prev = NULL;
	cell->next = head;

	if (head != NULL) {
		head->prev = cell;
	}
	head = cell;
	count++;
}

string DoublyLinkedListPriorityQueue::peek() {
	if (count == 0) error("is empty!!!");
	Cell* cell = head;
	string min = head->value;

	while (cell != NULL) {
		if (cell->value < min) min = cell->value;


		cell = cell->next;
	
	}
	return min;
}

string DoublyLinkedListPriorityQueue::dequeueMin() {
	if (count == 0) error("is empty!!!");
	string value = peek();
	Cell* cell = head;
	while (cell->value != value) {
		cell = cell->next;

	}
	if (cell->next == NULL && cell->prev == NULL) {
		head = NULL;
	}
	else if (cell->next == NULL && cell->prev != NULL) {
		cell->prev->next = NULL;
	}
	else if (cell->next != NULL && cell->prev == NULL) {
		head = cell->next;
		head->prev = NULL;
	}
	else {
		cell->prev->next = cell->next;
		cell->next->prev = cell->prev;
	}

	count--;
	delete cell;
	return value;

}

