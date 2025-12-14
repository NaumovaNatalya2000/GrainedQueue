#pragma once
#include <iostream>
#include <mutex>
#include <thread>

struct Node
{
	int value;
	Node* next;
	std::mutex node_mutex;
	Node(int val) : value(val), next(nullptr) {}
};

class FineGrainedQueue
{
private:
	Node* head;
	std::mutex queue_mutex;
public:
	//конструктор по умолчанию
	FineGrainedQueue();
	~FineGrainedQueue();
	void insertIntoMiddle(int value, int pos);
	void remove(int value);
	void printQueue();
};

