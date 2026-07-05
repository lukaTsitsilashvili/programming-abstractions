/*************************************************************
 * File: pqueue-vector.cpp
 *
 * Implementation file for the VectorPriorityQueue
 * class.
 */
 
#include "pqueue-vector.h"
#include "error.h"
#include <algorithm>

VectorPriorityQueue::VectorPriorityQueue() {

}

VectorPriorityQueue::~VectorPriorityQueue() {

}


int VectorPriorityQueue::size() {
	
	return v.size();
}

bool VectorPriorityQueue::isEmpty() {
	
	return v.size() == 0;
}

void VectorPriorityQueue::enqueue(string value) {

	v.push_back(value);
}

string VectorPriorityQueue::peek() {
	if (size() == 0) {
		error("empty queue!!!");
	}

	vector<string>::iterator min = min_element(v.begin(), v.end());
	return *min;

}

string VectorPriorityQueue::dequeueMin() {
	if (size() == 0) {
		error("empty queue!!!");
	}
	vector<string>::iterator min = min_element(v.begin(), v.end());

	string ans = *min;
	v.erase(min);
	return ans;
}

