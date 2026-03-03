#ifndef XARRAYLIST_H
#define XARRAYLIST_H

#include "list/IList.h"
#include <memory.h>
#include <sstream>
#include <iostream>
#include <type_traits>
using namespace std;

template <class T>
class XArrayList : public IList<T>
{
public:
    class Iterator;

protected:
    T *elements;                     // Array to store the elements
    int m_capacity;                  // Current capacity of the array
    int m_size;                      // Actual number of elements in the list
    bool (*compareElements)(T &lhs, T &rhs);  // Function to compare two elements
    void (*deleteCallback)(XArrayList<T> *);   // Callback to free user data

public:
    XArrayList(
        void (*deleteCallback)(XArrayList<T> *) = nullptr,
        bool (*compareElements)(T &, T &) = nullptr,
        int initialCapacity = 10);
    XArrayList(const XArrayList<T> &otherList);
    XArrayList<T> &operator=(const XArrayList<T> &otherList);
    ~XArrayList();

    // Methods inherited from IList
    void add(T element);
    void add(int index, T element);
    T removeAt(int index);
    bool removeItem(T element, void (*removeElementData)(T) = nullptr);
    bool empty();
    int size();
    void clear();
    T &get(int index);
    int indexOf(T element);
    bool contains(T element);
    string toString(string (*elementToString)(T &) = nullptr);

    void println(string (*elementToString)(T &) = nullptr)
    {
        cout << toString(elementToString) << endl;
    }
    void setDeleteCallback(void (*deleteCallback)(XArrayList<T> *) = nullptr)
    {
        this->deleteCallback = deleteCallback;
    }

    Iterator begin()
    {
        return Iterator(this, 0);
    }
    Iterator end()
    {
        return Iterator(this, m_size);
    }

    static void free(XArrayList<T> *list)
    {
        typename XArrayList<T>::Iterator it = list->begin();
        while (it != list->end())
        {
            delete *it;
            ++it;
        }
    }

protected:
    void checkIndex(int index);
    void ensureCapacity(int index);

    static bool equals(T &lhs, T &rhs, bool (*compareElements)(T &, T &))
    {
        if (compareElements != nullptr)
            return compareElements(lhs, rhs);
        else {
            if constexpr (std::is_pointer<T>::value)
                return lhs == rhs;
            else
                return memcmp(&lhs, &rhs, sizeof(T)) == 0;
        }
    }

    void copyFrom(const XArrayList<T> &otherList);
    void removeInternalData();

public:
    class Iterator
    {
    private:
        int index;               // Current position in the list
        XArrayList<T> *list;     // Pointer to the containing list

    public:
        Iterator(XArrayList<T> *list = nullptr, int index = 0)
        {
            this->list = list;
            this->index = index;
        }
        Iterator &operator=(const Iterator &other)
        {
            index = other.index;
            list = other.list;
            return *this;
        }
        void remove(void (*removeElementData)(T) = nullptr)
        {
            T element = list->removeAt(index);
            if (removeElementData != nullptr)
                removeElementData(element);
            index -= 1; 
        }

        T &operator*()
        {
            return list->elements[index];
        }
        bool operator!=(const Iterator &other)
        {
            return index != other.index;
        }

        Iterator &operator++()
        {
            index++;
            return *this;
        }
        // Postfix ++ overload
        Iterator operator++(int)
        {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }
    };
};

//////////////////////////////////////////////////////////////////
//           IMPLEMENTATION OF MEMBER FUNCTIONS              //
//////////////////////////////////////////////////////////////////

template <class T>
XArrayList<T>::XArrayList(
    void (*deleteCallback)(XArrayList<T> *),
    bool (*compareElements)(T &, T &),
    int initialCapacity)
{
    m_capacity = (initialCapacity > 0) ? initialCapacity : 10;
    m_size = 0;
    elements = new T[m_capacity];
    this->compareElements = compareElements;
    this->deleteCallback = deleteCallback;
}

template <class T>
void XArrayList<T>::copyFrom(const XArrayList<T> &otherList)
{
    m_capacity = otherList.m_capacity;
    m_size = otherList.m_size;
    elements = new T[m_capacity];
    this->compareElements = otherList.compareElements;
    this->deleteCallback = otherList.deleteCallback;
    int i = 0;
    while (i < m_size)
    {
        elements[i] = otherList.elements[i];
        i++;
    }
}

template <class T>
void XArrayList<T>::removeInternalData()
{
    if (this->deleteCallback != nullptr)
        this->deleteCallback(this);
    delete[] elements;
    elements = nullptr;
}

template <class T>
XArrayList<T>::XArrayList(const XArrayList<T> &otherList)
{
    copyFrom(otherList);
}

template <class T>
XArrayList<T> &XArrayList<T>::operator=(const XArrayList<T> &otherList)
{
    if (this != &otherList)
    {
        removeInternalData();
        copyFrom(otherList);
    }
    return *this;
}

template <class T>
XArrayList<T>::~XArrayList()
{
    removeInternalData();
}

template <class T>
void XArrayList<T>::add(T element)
{
    ensureCapacity(m_size);
    elements[m_size] = element;
    m_size++;
}

template <class T>
void XArrayList<T>::add(int index, T element)
{
    if (index < 0 || index > m_size)
        throw out_of_range("Index is out of range!");
    ensureCapacity(m_size);
    int i = m_size;
    while (i > index)
    {
        elements[i] = elements[i - 1];
        i--;
    }
    elements[index] = element;
    m_size++;
}

template <class T>
T XArrayList<T>::removeAt(int index)
{
    checkIndex(index);
    T removedElement = elements[index];
    int i = index;
    while (i < m_size - 1)
    {
        elements[i] = elements[i + 1];
        i++;
    }
    m_size--;
    return removedElement;
}

template <class T>
bool XArrayList<T>::removeItem(T element, void (*removeElementData)(T))
{
    int idx = indexOf(element);
    if (idx == -1) return false;
    T removedElement = removeAt(idx);
    if (removeElementData != nullptr)
        removeElementData(removedElement);
    return true;
}

template <class T>
bool XArrayList<T>::empty()
{
    return m_size == 0;
}

template <class T>
int XArrayList<T>::size()
{
    return m_size;
}

template <class T>
void XArrayList<T>::clear()
{
    if (this->deleteCallback != nullptr)
        this->deleteCallback(this);
    m_size = 0;
}

template <class T>
T &XArrayList<T>::get(int index)
{
    checkIndex(index);
    return elements[index];
}

template <class T>
int XArrayList<T>::indexOf(T element)
{
    int i = 0;
    while (i < m_size)
    {
        if (equals(elements[i], element, compareElements))
            return i;
        i++;
    }
    return -1;
}

template <class T>
bool XArrayList<T>::contains(T element)
{
    return indexOf(element) != -1;
}

template <class T>
string XArrayList<T>::toString(string (*elementToString)(T &))
{
    stringstream ss;
    ss << "[";
    int i = 0;
    while (i < m_size)
    {
        if (i > 0)
            ss << ", ";
        if (elementToString != nullptr)
            ss << elementToString(elements[i]);
        else
            ss << elements[i];
        i++;
    }
    ss << "]";
    return ss.str();
}

template <class T>
void XArrayList<T>::checkIndex(int index)
{
    if (index < 0 || index >= m_size)
        throw out_of_range("Index is out of range!");
}

template <class T>
void XArrayList<T>::ensureCapacity(int index)
{
    if (index >= m_capacity)
    {
        try {
            int newCapacity = m_capacity * 2;
            T *newElements = new T[newCapacity];
            int i = 0;
            while (i < m_size)
            {
                newElements[i] = elements[i];
                i++;
            }
            delete[] elements;
            elements = newElements;
            m_capacity = newCapacity;
        } catch (const std::bad_alloc &e) {
            throw out_of_range("Memory allocation failed!");
        }
    }
}

#endif // XARRAYLIST_H
