#include "FineGrainedQueue.h"

FineGrainedQueue::FineGrainedQueue(): head(nullptr){}

FineGrainedQueue::~FineGrainedQueue()
{
	//блокируем мьютекс всего списка перед удалением
	//проставляем head в nullptr - теперь никто не сможет завладеть данными
	queue_mutex.lock();
	Node* cur = head;
	head = nullptr;
	queue_mutex.unlock();
	//удаляем все ноды
	while (cur) {
		Node* to_delete = cur;
		cur = cur->next;
		delete to_delete;
	}
	
}

void FineGrainedQueue::insertIntoMiddle(int value, int pos)
{
	//обработка некорректно переданного pos
	if (pos < 0) {
		std::cout << "Позиция переданная в функцию некорректная. Позиция должна быть >=0" << std::endl;
		return;
	}
	//здесь нам еще не нужна блокировка
	Node* new_node = new Node(value);
	////////////////////вставка в начало списка////////////////////
	if (pos == 0) {
		//отрабатываем вариант пустого списка - блокируем весь список
		queue_mutex.lock();
		if (head == nullptr) {
			head = new_node;
			queue_mutex.unlock();
			return;
		}
		//если происходит вставка в начало списка нужно заблокировать head
		head->node_mutex.lock();
		//head уже заблокирован - теперь можно убрать блокировку всего списка
		queue_mutex.unlock();
		new_node->next = head;
		head = new_node;
		head->next->node_mutex.unlock();
		return;
	}
	////////////////////вставка в пустую очередь////////////////////
	queue_mutex.lock();
	if (head == nullptr) {
		head = new_node;
		queue_mutex.unlock();
		return;
	}
	queue_mutex.unlock();
	//вставка, если pos > 0
	//блокируем queue_mutex для защиты head
	queue_mutex.lock();
	Node* prev = head;
	//блокируем мьютекс текущего узла
	prev->node_mutex.lock();
	//разблокируем queue_mutex
	queue_mutex.unlock();
	int counter = 0; //счетчик
	Node* cur = prev->next;
	while (cur != nullptr && counter < pos - 1) {
		//блокируем следующий узел перед разблокировкой предыдущего
		cur->node_mutex.lock();
		//разблокируем предыдущий узел
		prev->node_mutex.unlock();
		//переходим к следующему узлу
		prev = cur;
		cur = cur->next;
		counter++;
	}
	new_node->next = cur;
	prev->next = new_node;
	prev->node_mutex.unlock();
}

void FineGrainedQueue::remove(int value)
{
	Node* prev;
	Node* cur;
	//блокируем весь список
	queue_mutex.lock();
	prev = head;
	//если список пустой - выходим
	if (prev == nullptr) {
		queue_mutex.unlock();
		return;
	}
	prev->node_mutex.lock();

	//случай удаления первого элемента
	if (prev->value == value) {
		head = prev->next;
		queue_mutex.unlock();
		prev->node_mutex.unlock();
		delete prev;
		return;
	}

	cur = prev->next;
	if (cur) {
		cur->node_mutex.lock();
	}
	queue_mutex.unlock();
	
	//пока указатель на текущий элемент не нулевой
	while (cur) {
		//если нашли элемент для удаления то удаляем его
		if (cur->value == value) {
			prev->next = cur->next;
			prev->node_mutex.unlock();
			cur->node_mutex.unlock();
			delete cur;
			return;
		}
		//если не нашли элемент для удаления, то двигаемся дальше по очереди
		if (cur->next != nullptr) {
			cur->next->node_mutex.lock();
		}
		prev->node_mutex.unlock();
		prev = cur;
		cur = cur->next;
	}
	prev->node_mutex.unlock();
}

void FineGrainedQueue::printQueue()
{
	//для вывода значений не используем гранулярную блокировку, так как нам нужно вывести все значения на текущий момент
	std::lock_guard<std::mutex>lk(queue_mutex);
	Node* cur = head;
	if (cur == nullptr) {
		std::cout << "Список пуст" << std::endl;
	}
	while (cur != nullptr) {
		std::cout << cur->value << "\t";
		cur = cur->next;
	}
	std::cout << std::endl;
}
