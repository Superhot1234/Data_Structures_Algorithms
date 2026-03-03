#ifndef DLINKEDLIST_H
#define DLINKEDLIST_H

#include "list/IList.h"

#include <sstream>
#include <iostream>
#include <type_traits>
using namespace std;

template <class T>
class DLinkedList : public IList<T>
{
public:
    // Nested Node class
    class Node {
    public:
        T data;
        Node* next;
        Node* prev;

        Node(Node* nextNode = nullptr, Node* prevNode = nullptr)
            : next(nextNode), prev(prevNode) {}
        Node(T data, Node* nextNode = nullptr, Node* prevNode = nullptr)
            : data(data), next(nextNode), prev(prevNode) {}
    };

    // Forward iterator class
    class Iterator {
    public:
        Iterator(DLinkedList<T>* listPtr = nullptr, bool begin = true)
            : list(listPtr)
        {
            current = (list != nullptr) ? (begin ? list->head->next : list->tail) : nullptr;
        }

        Iterator& operator=(const Iterator& other) {
            list = other.list;
            current = other.current;
            return *this;
        }

        T& operator*() {
            return current->data;
        }

        Iterator& operator++() {
            current = current->next;
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }

        bool operator!=(const Iterator& other) {
            return current != other.current;
        }

        // Remove the current node and update iterator
        void remove(void (*deleteElementData)(T) = nullptr) {
            current->prev->next = current->next;
            current->next->prev = current->prev;
            Node* nodeToRemove = current;
            if (deleteElementData != nullptr)
                deleteElementData(current->data);
            // Move iterator back to the previous node
            current = nodeToRemove->prev;
            delete nodeToRemove;
            list->m_size--;
        }
    private:
        DLinkedList<T>* list;
        Node* current;
    };

    // Reverse iterator class
    class ReverseIterator {
    public:
        ReverseIterator(DLinkedList<T>* listPtr = nullptr, bool last = true)
            : list(listPtr)
        {
            current = (list != nullptr) ? (last ? list->tail->prev : list->head) : nullptr;
        }

        ReverseIterator& operator=(const ReverseIterator& other) {
            list = other.list;
            current = other.current;
            return *this;
        }

        T& operator*() {
            return current->data;
        }

        // Moving backward in the list (which is logically moving forward)
        ReverseIterator& operator--() {
            current = current->prev;
            return *this;
        }

        ReverseIterator operator--(int) {
            ReverseIterator temp = *this;
            --(*this);
            return temp;
        }

        bool operator!=(const ReverseIterator& other) {
            return current != other.current;
        }

        // Remove the current node and update iterator
        void remove(void (*deleteElementData)(T) = nullptr) {
            current->prev->next = current->next;
            current->next->prev = current->prev;
            Node* nodeToRemove = current;
            if (deleteElementData != nullptr)
                deleteElementData(current->data);
            // Move iterator to the next node (in reverse order, that is backward)
            current = nodeToRemove->next;
            delete nodeToRemove;
            list->m_size--;
        }
    private:
        DLinkedList<T>* list;
        Node* current;
    };

public:
    // Constructor with optional delete and compare callbacks
    DLinkedList(
        void (*delCallback)(DLinkedList<T>*) = nullptr,
        bool (*cmpItems)(T&, T&) = nullptr)
        : m_size(0), compareItems(cmpItems), deleteCallback(delCallback)
    {
        head = new Node();
        tail = new Node();
        head->next = tail;
        tail->prev = head;
    }

    // Copy constructor
    DLinkedList(const DLinkedList<T>& list)
        : m_size(0), compareItems(list.compareItems), deleteCallback(list.deleteCallback)
    {
        head = new Node();
        tail = new Node();
        head->next = tail;
        tail->prev = head;
        copyFrom(list);
    }

    // Assignment operator
    DLinkedList<T>& operator=(const DLinkedList<T>& list) {
        if (this != &list) {
            removeInternalData();
            compareItems = list.compareItems;
            deleteCallback = list.deleteCallback;
            copyFrom(list);
        }
        return *this;
    }

    ~DLinkedList() {
        removeInternalData();
        delete head;
        delete tail;
    }

    // Add element at the end
    void add(T element) {
        Node* newNode = new Node(element);
        newNode->prev = tail->prev;
        newNode->next = tail;
        tail->prev->next = newNode;
        tail->prev = newNode;
        m_size++;
    }

    // Insert element at specified index
    void add(int index, T element) {
        if (index < 0 || index > m_size) {
            throw std::out_of_range("Index out of range");
        }
        if (index == m_size) {
            add(element);
            return;
        }
        Node* previousNode = getNodeBefore(index);
        Node* newNode = new Node(element);
        newNode->next = previousNode->next;
        newNode->prev = previousNode;
        previousNode->next->prev = newNode;
        previousNode->next = newNode;
        m_size++;
    }

    // Remove element at specified index
    T removeAt(int index) {
        if (index < 0 || index >= m_size) {
            throw std::out_of_range("Index out of range");
        }
        Node* previousNode = getNodeBefore(index);
        Node* nodeToRemove = previousNode->next;
        T removedData = nodeToRemove->data;
        previousNode->next = nodeToRemove->next;
        nodeToRemove->next->prev = previousNode;
        delete nodeToRemove;
        m_size--;
        return removedData;
    }

    // Remove first occurrence of element
    bool removeItem(T element, void (*deleteElementData)(T) = nullptr) {
        Node* current = head->next;
        while (current != tail) {
            if (equals(current->data, element, compareItems)) {
                current->prev->next = current->next;
                current->next->prev = current->prev;
                if (deleteElementData != nullptr)
                    deleteElementData(current->data);
                delete current;
                m_size--;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    bool empty() {
        return m_size == 0;
    }

    int size() {
        return m_size;
    }

    // Clear the list
    void clear() {
        removeInternalData();
        head->next = tail;
        tail->prev = head;
        m_size = 0;
    }

    // Get reference to element at index
    T& get(int index) {
        if (index < 0 || index >= m_size) {
            throw std::out_of_range("Index out of range");
        }
        Node* previousNode = getNodeBefore(index);
        return previousNode->next->data;
    }

    // Return index of element (or -1 if not found)
    int indexOf(T element) {
        Node* current = head->next;
        int idx = 0;
        while (current != tail) {
            if (equals(current->data, element, compareItems))
                return idx;
            current = current->next;
            idx++;
        }
        return -1;
    }

    bool contains(T element) {
        return indexOf(element) >= 0;
    }

    // Convert list to string representation
    string toString(string (*elementToString)(T&) = nullptr) {
        stringstream ss;
        ss << "[";
        Node* current = head->next;
        bool first = true;
        while (current != tail) {
            if (!first)
                ss << ", ";
            if (elementToString != nullptr)
                ss << elementToString(current->data);
            else
                ss << current->data;
            first = false;
            current = current->next;
        }
        ss << "]";
        return ss.str();
    }

    void println(string (*elementToString)(T&) = nullptr) {
        cout << toString(elementToString) << endl;
    }

    void setDeleteCallback(void (*callback)(DLinkedList<T>*) = nullptr) {
        deleteCallback = callback;
    }

    // Compare list with an array
    bool contains(T array[], int arraySize) {
        int idx = 0;
        Iterator it = begin();
        while (it != end()) {
            if (idx >= arraySize || !equals(*it, array[idx], compareItems))
                return false;
            ++it;
            idx++;
        }
        return true;
    }

    // Static function to free user data
    static void free(DLinkedList<T>* list) {
        Iterator it = list->begin();
        while (it != list->end()) {
            delete *it;
            ++it;
        }
    }

    // Iterator access
    Iterator begin() {
        return Iterator(this, true);
    }
    Iterator end() {
        return Iterator(this, false);
    }
    ReverseIterator rbegin() {
        return ReverseIterator(this, true);
    }
    ReverseIterator rend() {
        return ReverseIterator(this, false);
    }

protected:
    // Helper: equality check using optional custom comparator
    static bool equals(T& lhs, T& rhs, bool (*cmpItems)(T&, T&)) {
        if (cmpItems == nullptr)
            return lhs == rhs;
        else
            return cmpItems(lhs, rhs);
    }

    // Copy elements from another list
    void copyFrom(const DLinkedList<T>& list) {
        Node* current = list.head->next;
        while (current != list.tail) {
            add(current->data);
            current = current->next;
        }
    }

    // Remove all internal nodes (invoking delete callback if set)
    void removeInternalData() {
        if (deleteCallback != nullptr)
            deleteCallback(this);
        Node* current = head->next;
        while (current != tail) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    // Get the node immediately before the node at a given index
    Node* getNodeBefore(int index) {
        if (index < 0 || index > m_size)
            return nullptr;
        if (index <= m_size / 2) {
            Node* current = head;
            int i = 0;
            while (i < index) {
                current = current->next;
                i++;
            }
            return current;
        } else {
            Node* current = tail;
            int i = m_size;
            while (i > index) {
                current = current->prev;
                i--;
            }
            return current->prev;
        }
    }

private:
    Node* head;           // Sentinel head
    Node* tail;           // Sentinel tail
    int m_size;           // Number of elements
    bool (*compareItems)(T&, T&);
    void (*deleteCallback)(DLinkedList<T>*);
};

template <class T>
using List = DLinkedList<T>;

#endif // DLINKEDLIST_H
