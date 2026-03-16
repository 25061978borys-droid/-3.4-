#include <iostream>

struct Node {
    int data;
    Node* next;
};

// --- Допоміжні функції ---

void append(Node*& head, int value) {
    Node* newNode = new Node{ value, nullptr };
    if (!head) {
        head = newNode;
        head->next = head;
        return;
    }
    Node* temp = head;
    while (temp->next != head) temp = temp->next;
    temp->next = newNode;
    newNode->next = head;
}

void printList(Node* head) {
    if (!head) {
        std::cout << "List is empty" << std::endl;
        return;
    }
    Node* temp = head;
    do {
        std::cout << temp->data << " -> ";
        temp = temp->next;
    } while (temp != head);
    std::cout << "(back to start)" << std::endl;
}

// --- Ітераційне видалення ВСІХ значень ---

void removeAll(Node*& head, int target) {
    if (!head) return;

    Node* curr = head;
    Node* prev = nullptr;

    // Знаходимо останній елемент, щоб коректно видаляти голову
    Node* last = head;
    while (last->next != head) last = last->next;

    // Кількість елементів для перевірки (щоб не зациклитись)
    // Рахуємо початкову кількість, щоб ітераційно пройти рівно стільки разів
    int count = 0;
    Node* temp = head;
    do {
        count++;
        temp = temp->next;
    } while (temp != head);

    for (int i = 0; i < count; i++) {
        if (curr->data == target) {
            if (curr == head && curr->next == head) { // Єдиний вузол
                delete curr;
                head = nullptr;
                return;
            }

            Node* toDelete = curr;
            if (curr == head) {
                head = head->next;
                last->next = head;
                curr = head; // Переходимо до наступного
            }
            else {
                prev->next = curr->next;
                curr = curr->next; // Переходимо до наступного
                if (toDelete == last) last = prev;
            }
            delete toDelete;
        }
        else {
            prev = curr;
            curr = curr->next;
        }
    }
}

int main() {
    Node* list = nullptr;
    int data[] = { 10, 20, 10, 30, 10 };
    for (int v : data) append(list, v);

    std::cout << "Before deleting: ";
    printList(list);

    int target = 10;
    std::cout << "Deleting all: " << target << std::endl;
    removeAll(list, target);

    std::cout << "After deleting: ";
    printList(list);

    return 0;
}