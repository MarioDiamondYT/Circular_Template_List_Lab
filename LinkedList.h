//
// Created by Christopher Vaughn on 10/24/25.
//

#ifndef CIRCULARTEMPLATEDLIST_LINKEDLIST_H
#define CIRCULARTEMPLATEDLIST_LINKEDLIST_H

#include "Media.h"
#include <iostream>

template <typename T>
struct Node {
    T* data;
    Node<T>* next;

    Node(T* media) : data(media), next(nullptr) {}
};

// === 5. Hard-coded LinkedList Class (Singly, Non-Circular) ===
// This list is only capable of managing Media* objects (Song*, Podcast*, etc.) and is forward-only.
template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    Node<T>* current;

public:
    // Constructor: Initializes an empty list
    LinkedList()
        : head(nullptr),
          tail(nullptr),
          current(nullptr) {}

    // Destructor: Cleans up all nodes and the Media objects they point to.
    ~LinkedList() {

        if (head == nullptr)
            return;

        Node<T>* temp = head->next;

        while (temp != head) {

            Node<T>* nextNode = temp->next;

            delete temp->data;
            delete temp;

            temp = nextNode;
        }

        delete head->data;
        delete head;

        head = nullptr;
        tail = nullptr;
        current = nullptr;

        std::cout << "\n[Playlist cleanup complete. All memory deallocated.]"
                  << std::endl;
    }

    // Insertion: Adds a new Media pointer to the end of the list.
    void insert(T* newMedia) {
        Node<T>* newNode = new Node<T>(newMedia);

        if (head == nullptr) {

            head = newNode;
            tail = newNode;
            current = head;

            tail->next = head;
        }
        else {

            newNode->next = head;

            tail->next = newNode;

            tail = newNode;
        }
    }

    // Traversal: Displays all media items in the list.
    void displayList() const {
        if (head == nullptr) {
            std::cout << "\n[Playlist is empty.]" << std::endl;
            return;
        }

        std::cout << "\n--- Current Playlist ---" << std::endl;
        Node<T>* temp = head;
        int index = 1;

        do {
            std::cout << index++ << ". "
                      << temp->data->toString()
                      << std::endl;

            temp = temp->next;

        } while (temp != head);

        std::cout << "------------------------" << std::endl;
    }
    // Simple play method for demonstration (students will expand this later)
    void playCurrent() const {
        if (head != nullptr) {
            head->data->play(); // Calls the virtual play() method
        } else {
            std::cout << "[Playlist is empty. Nothing to play.]" << std::endl;
        }
    }
    void playNext() {
        if (current == nullptr) {
            std::cout << "[Playlist is empty.]" << std::endl;
            return;
        }

        current->data->play();
        current = current->next;
    }
};

#endif //CIRCULARTEMPLATEDLIST_LINKEDLIST_H