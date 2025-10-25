#include <iostream>
#include <mutex>

struct Node
{
    int value;
    Node* next;
    std::mutex* node_mutex;

    Node(int val) : value(val), next(nullptr), node_mutex(new std::mutex()) {}
};

class FineGrainedQueue
{
public:
    Node* head;
    std::mutex* queue_mutex;

    FineGrainedQueue() {
        head = nullptr;
        queue_mutex = new std::mutex();
    }

    // Метод для вставки узла в середину или конец списка
    void insertIntoMiddle(int value, int pos) {
        Node* newNode = new Node(value);

        // Если список пуст (на всякий случай)
        if (!head) {
            head = newNode;
            return;
        }

        Node* prev = head;
        prev->node_mutex->lock();  // блокируем первый узел

        Node* curr = prev->next;
        if (curr)
            curr->node_mutex->lock();  // блокируем следующий узел

        int index = 1;  // позиция 1 = после head
        while (curr && index < pos) {
            prev->node_mutex->unlock();  // предыдущий узел больше не нужен

            prev = curr;
            curr = curr->next;
            if (curr)
                curr->node_mutex->lock();  // блокируем следующий узел
            index++;
        }

        // Вставляем новый узел
        newNode->next = curr;
        prev->next = newNode;

        // Разблокируем последний узел
        if (curr)
            curr->node_mutex->unlock();
        prev->node_mutex->unlock();
    }

    // Метод для печати списка (для проверки)
    void printList() {
        Node* curr = head;
        while (curr) {
            std::cout << curr->value << " -> ";
            curr = curr->next;
        }
        std::cout << "nullptr\n";
    }
};

int main() {
    FineGrainedQueue queue;

    // Создаем начальный список
    queue.head = new Node(1);
    queue.head->next = new Node(2);
    queue.head->next->next = new Node(3);

    std::cout << "Исходный список:\n";
    queue.printList();

    queue.insertIntoMiddle(99, 2);  // вставка в позицию 2
    std::cout << "После вставки 99 в позицию 2:\n";
    queue.printList();

    queue.insertIntoMiddle(77, 10); // вставка в конец, pos > длина
    std::cout << "После вставки 77 в конец:\n";
    queue.printList();

    return 0;
}