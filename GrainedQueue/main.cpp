#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include "FineGrainedQueue.h"

std::mutex printMutex;
void print(std::string str) {
	std::lock_guard<std::mutex> lk(printMutex);
	std::cout << str << std::endl;
}

int main() {
	setlocale(LC_ALL, "");
	FineGrainedQueue FG;
	std::vector<std::thread> threads;
	threads.push_back(std::thread(
		[&FG]() {
			for (int i{}; i < 10; i++) {
				FG.insertIntoMiddle(i, i % 3); //вставляем псевдорандомно
				std::this_thread::sleep_for(std::chrono::milliseconds(10));
			}
			print("===[Поток 1]: Вставка завершена===");
		}
	));

	threads.push_back(std::thread(
		[&FG]() {
			for (int i{}; i < 10; i++) {
				FG.insertIntoMiddle(i*100, i % 4); //вставляем псевдорандомно
				std::this_thread::sleep_for(std::chrono::milliseconds(10));
			}
			print("===[Поток 2]: Вставка завершена===");
		}
	));

	threads.push_back(std::thread(
		[&FG]() {
			std::this_thread::sleep_for(std::chrono::milliseconds(50)); // Ждем, чтобы что-то вставилось
			for (int i = 0; i < 5; i++) {
				FG.remove(i);
				std::this_thread::sleep_for(std::chrono::milliseconds(20));
			}
			print("Поток 3: удаление завершено");
		}));

	threads.push_back(std::thread([&FG]() {
		for (int i = 0; i < 5; i++) {
			std::this_thread::sleep_for(std::chrono::milliseconds(30));
			std::cout << "Состояние очереди: " << std::endl;
			FG.printQueue();
		}
		}));

	for (auto& t : threads) {
		t.join();
	}

	print("===Финальное состояние очереди:===");
	FG.printQueue();
}