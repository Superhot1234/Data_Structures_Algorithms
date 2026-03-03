#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include "list/XArrayList.h"
#include "list/DLinkedList.h"
#include <sstream>
#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <cmath>

using namespace std;

// Forward declarations
template <typename T>
class List1D;
template <typename T>
class List2D;

template <typename T>
ostream &operator<<(ostream &os, const List1D<T> &list);
template <typename T>
ostream &operator<<(ostream &os, const List2D<T> &matrix);

// -------------------- List1D --------------------
template <typename T>
class List1D {
private:
    // Pointer to the internal list implementation (using XArrayList)
    IList<T> *listImpl;

public:
    List1D();
    List1D(int numElements);
    List1D(const T *array, int numElements);
    List1D(const List1D<T> &other);
    List1D<T>& operator=(const List1D<T>& other); 
    virtual ~List1D();

    int size() const;
    T get(int index) const;
    void set(int index, T value);
    void add(const T &value);
    string toString() const;

    friend ostream &operator<< <>(ostream &os, const List1D<T> &list);
};

// -------------------- List2D --------------------
template <typename T>
class List2D {
private:
    // Pointer to the internal matrix implementation (a list of lists)
    IList<IList<T>*> *matrixImpl;

public:
    List2D();
    List2D(List1D<T> *array, int numRows);
    List2D(const List2D<T> &other);
    List2D<T>& operator=(const List2D<T>& other); 
    virtual ~List2D();

    int rows() const;
    void setRow(int rowIndex, const List1D<T> &row);
    T get(int rowIndex, int colIndex) const;
    List1D<T> getRow(int rowIndex) const;
    string toString() const;

    friend ostream &operator<< <>(ostream &os, const List2D<T> &matrix);
};

// -------------------- InventoryAttribute --------------------
struct InventoryAttribute {
    string name;
    double value;
    InventoryAttribute() : name(""), value(0.0) {}
    InventoryAttribute(const string &name, double value) : name(name), value(value) {}
    string toString() const { return name + ": " + to_string(value); }
};

inline ostream &operator<<(ostream &os, const InventoryAttribute &attr) {
    os << attr.toString();
    return os;
}

// -------------------- InventoryManager --------------------
class InventoryManager {
private:
    // Matrix of product attributes
    List2D<InventoryAttribute> attributesMatrix;
    // List of product names
    List1D<string> productNames;
    // List of product quantities
    List1D<int> productQuantities;

public:
    InventoryManager();
    InventoryManager(const List2D<InventoryAttribute> &matrix,
                     const List1D<string> &names,
                     const List1D<int> &quantities);
    InventoryManager(const InventoryManager &other);

    int size() const;
    List1D<InventoryAttribute> getProductAttributes(int index) const;
    string getProductName(int index) const;
    int getProductQuantity(int index) const;
    void updateQuantity(int index, int newQuantity);
    void addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity);
    void removeProduct(int index);

    List1D<string> query(const string &attributeName, const double &minValue,
                         const double &maxValue, int minQuantity, bool ascending) const;

    void removeDuplicates();

    static InventoryManager merge(const InventoryManager &inv1,
                                  const InventoryManager &inv2);

    void split(InventoryManager &section1,
               InventoryManager &section2,
               double ratio) const;

    List2D<InventoryAttribute> getAttributesMatrix() const;
    List1D<string> getProductNames() const;
    List1D<int> getQuantities() const;
    string toString() const;
};

// -------------------- List1D Method Definitions --------------------
template <typename T>
List1D<T>::List1D() {
    listImpl = new XArrayList<T>();
}

template <typename T>
List1D<T>::List1D(int numElements) {
    listImpl = new XArrayList<T>();
    int i = 0;
    while(i < numElements) {
        listImpl->add(T());
        i++;
    }
}

template <typename T>
List1D<T>::List1D(const T *array, int numElements) {
    listImpl = new XArrayList<T>();
    int i = 0;
    while(i < numElements) {
        listImpl->add(array[i]);
        i++;
    }
}

template <typename T>
List1D<T>::List1D(const List1D<T> &other) {
    listImpl = new XArrayList<T>();
    int i = 0;
    while(i < other.size()) {
        listImpl->add(other.get(i));
        i++;
    }
}

template <typename T>
List1D<T>& List1D<T>::operator=(const List1D<T>& other) {
    if(this != &other) {
        delete listImpl;
        listImpl = new XArrayList<T>();
        int i = 0;
        while(i < other.size()) {
            listImpl->add(other.get(i));
            i++;
        }
    }
    return *this;
}

template <typename T>
List1D<T>::~List1D() {
    delete listImpl;
}

template <typename T>
int List1D<T>::size() const {
    return listImpl->size();
}

template <typename T>
T List1D<T>::get(int index) const {
    return listImpl->get(index);
}

template <typename T>
void List1D<T>::set(int index, T value) {
    if(index >= 0 && index < listImpl->size()) {
        listImpl->get(index) = value;
    } else {
        throw out_of_range("Index out of range");
    }
}

template <typename T>
void List1D<T>::add(const T &value) {
    listImpl->add(value);
}

template <typename T>
string List1D<T>::toString() const {
    stringstream ss;
    ss << "[";
    int i = 0;
    while(i < size()) {
        if(i > 0)
            ss << ", ";
        ss << get(i);
        i++;
    }
    ss << "]";
    return ss.str();
}

template <typename T>
ostream &operator<<(ostream &os, const List1D<T> &list) {
    os << list.toString();
    return os;
}

// -------------------- List2D Method Definitions --------------------
template <typename T>
List2D<T>::List2D() {
    matrixImpl = new XArrayList<IList<T>*>();
}

template <typename T>
List2D<T>::List2D(List1D<T> *array, int numRows) {
    matrixImpl = new XArrayList<IList<T>*>();
    int i = 0;
    while(i < numRows) {
        IList<T>* newRow = new XArrayList<T>();
        int j = 0;
        while(j < array[i].size()) {
            newRow->add(array[i].get(j));
            j++;
        }
        matrixImpl->add(newRow);
        i++;
    }
}

template <typename T>
List2D<T>::List2D(const List2D<T> &other) {
    matrixImpl = new XArrayList<IList<T>*>();
    int i = 0;
    while(i < other.rows()) {
        List1D<T> otherRow = other.getRow(i);
        IList<T>* newRow = new XArrayList<T>();
        int j = 0;
        while(j < otherRow.size()) {
            newRow->add(otherRow.get(j));
            j++;
        }
        matrixImpl->add(newRow);
        i++;
    }
}

template <typename T>
List2D<T>& List2D<T>::operator=(const List2D<T>& other) {
    if(this != &other) {
        int i = 0;
        while(i < matrixImpl->size()) {
            delete matrixImpl->get(i);
            i++;
        }
        delete matrixImpl;
        matrixImpl = new XArrayList<IList<T>*>();
        i = 0;
        while(i < other.rows()) {
            List1D<T> otherRow = other.getRow(i);
            IList<T>* newRow = new XArrayList<T>();
            int j = 0;
            while(j < otherRow.size()) {
                newRow->add(otherRow.get(j));
                j++;
            }
            matrixImpl->add(newRow);
            i++;
        }
    }
    return *this;
}

template <typename T>
List2D<T>::~List2D() {
    int i = 0;
    while(i < matrixImpl->size()) {
        delete matrixImpl->get(i);
        i++;
    }
    delete matrixImpl;
}

template <typename T>
int List2D<T>::rows() const {
    return matrixImpl->size();
}

template <typename T>
void List2D<T>::setRow(int rowIndex, const List1D<T> &row) {
    if(rowIndex < 0 || rowIndex > matrixImpl->size()) {
        throw out_of_range("Row index out of range");
    }
    IList<T>* newRow = new XArrayList<T>();
    int i = 0;
    while(i < row.size()) {
        newRow->add(row.get(i));
        i++;
    }
    if(rowIndex < matrixImpl->size()) {
        delete matrixImpl->get(rowIndex);
        IList<IList<T>*>* updatedMatrix = new XArrayList<IList<T>*>();
        int j = 0;
        while(j < matrixImpl->size()) {
            if(j == rowIndex)
                updatedMatrix->add(newRow);
            else
                updatedMatrix->add(matrixImpl->get(j));
            j++;
        }
        delete matrixImpl;
        matrixImpl = updatedMatrix;
    } else {
        matrixImpl->add(newRow);
    }
}

template <typename T>
T List2D<T>::get(int rowIndex, int colIndex) const {
    if(rowIndex < 0 || rowIndex >= rows()) {
        throw out_of_range("Row index out of range");
    }
    IList<T>* row = matrixImpl->get(rowIndex);
    if(colIndex < 0 || colIndex >= row->size()) {
        throw out_of_range("Column index out of range");
    }
    return row->get(colIndex);
}

template <typename T>
List1D<T> List2D<T>::getRow(int rowIndex) const {
    if(rowIndex < 0 || rowIndex >= rows()) {
        throw out_of_range("Row index out of range");
    }
    IList<T>* row = matrixImpl->get(rowIndex);
    List1D<T> result;
    int i = 0;
    while(i < row->size()) {
        result.add(row->get(i));
        i++;
    }
    return result;
}

template <typename T>
string List2D<T>::toString() const {
    stringstream ss;
    ss << "[";
    int i = 0;
    while(i < rows()) {
        if(i > 0)
            ss << ", ";
        ss << getRow(i).toString();
        i++;
    }
    ss << "]";
    return ss.str();
}

template <typename T>
ostream &operator<<(ostream &os, const List2D<T> &matrix) {
    os << matrix.toString();
    return os;
}

// -------------------- InventoryManager Method Definitions --------------------
InventoryManager::InventoryManager() {
    attributesMatrix = List2D<InventoryAttribute>();
    productNames = List1D<string>();
    productQuantities = List1D<int>();
}

InventoryManager::InventoryManager(const List2D<InventoryAttribute> &matrix,
                                   const List1D<string> &names,
                                   const List1D<int> &quantities) {
    attributesMatrix = List2D<InventoryAttribute>(matrix);
    productNames = List1D<string>(names);
    productQuantities = List1D<int>(quantities);
}

InventoryManager::InventoryManager(const InventoryManager &other) {
    attributesMatrix = List2D<InventoryAttribute>(other.attributesMatrix);
    productNames = List1D<string>(other.productNames);
    productQuantities = List1D<int>(other.productQuantities);
}

int InventoryManager::size() const {
    return productNames.size();
}

List1D<InventoryAttribute> InventoryManager::getProductAttributes(int index) const {
    if(index < 0 || index >= size()) {
        throw out_of_range("Index is invalid!");
    }
    return attributesMatrix.getRow(index);
}

string InventoryManager::getProductName(int index) const {
    if(index < 0 || index >= size()) {
        throw out_of_range("Index is invalid!");
    }
    return productNames.get(index);
}

int InventoryManager::getProductQuantity(int index) const {
    if(index < 0 || index >= size()) {
        throw out_of_range("Index is invalid!");
    }
    return productQuantities.get(index);
}

void InventoryManager::updateQuantity(int index, int newQuantity) {
    if(index < 0 || index >= size()) {
        throw out_of_range("Index is invalid!");
    }
    productQuantities.set(index, newQuantity);
}

void InventoryManager::addProduct(const List1D<InventoryAttribute> &attributes, 
                                  const string &name, int quantity) {
    // Add a new row to the attributes matrix and update product name and quantity lists
    attributesMatrix.setRow(attributesMatrix.rows(), attributes);
    productNames.add(name);
    productQuantities.add(quantity);
}

void InventoryManager::removeProduct(int index) {
    if(index < 0 || index >= size()) {
        throw out_of_range("Index is invalid!");
    }
    
    List2D<InventoryAttribute> updatedAttributesMatrix;
    List1D<string> updatedProductNames;
    List1D<int> updatedQuantities;
    
    int i = 0;
    while(i < size()) {
        if(i != index) {
            updatedAttributesMatrix.setRow(updatedAttributesMatrix.rows(), getProductAttributes(i));
            updatedProductNames.add(getProductName(i));
            updatedQuantities.add(getProductQuantity(i));
        }
        i++;
    }
    
    attributesMatrix = updatedAttributesMatrix;
    productNames = updatedProductNames;
    productQuantities = updatedQuantities;
}

List1D<string> InventoryManager::query(const string &attributeName, const double &minValue,
                                         const double &maxValue, int minQuantity, bool ascending) const {
    List1D<string> result;
    int i = 0;
    while(i < size()) {
        List1D<InventoryAttribute> attributes = attributesMatrix.getRow(i);
        int attributeIndex = -1;
        int j = 0;
        while(j < attributes.size()) {
            if(attributes.get(j).name == attributeName) {
                attributeIndex = j;
                break;
            }
            j++;
        }
        if(attributeIndex != -1) {
            InventoryAttribute attr = attributes.get(attributeIndex);
            if(attr.value >= minValue && attr.value <= maxValue &&
               productQuantities.get(i) >= minQuantity) {
                result.add(productNames.get(i));
            }
        }
        i++;
    }
    if(ascending) {
        int m = 0;
        while(m < result.size() - 1) {
            int n = m + 1;
            while(n < result.size()) {
                if(result.get(m).compare(result.get(n)) > 0) {
                    string temp = result.get(m);
                    result.set(m, result.get(n));
                    result.set(n, temp);
                }
                n++;
            }
            m++;
        }
    }
    return result;
}

void InventoryManager::removeDuplicates() {
    int i = 0;
    while(i < size()) {
        int j = i + 1;
        while(j < size()) {
            if(productNames.get(i) == productNames.get(j)) {
                List1D<InventoryAttribute> firstAttributes = attributesMatrix.getRow(i);
                List1D<InventoryAttribute> secondAttributes = attributesMatrix.getRow(j);
                bool sameAttributes = true;
                if(firstAttributes.size() != secondAttributes.size()) {
                    sameAttributes = false;
                } else {
                    int k = 0;
                    while(k < firstAttributes.size() && sameAttributes) {
                        bool found = false;
                        int l = 0;
                        while(l < secondAttributes.size()) {
                            if(firstAttributes.get(k).name == secondAttributes.get(l).name &&
                               firstAttributes.get(k).value == secondAttributes.get(l).value) {
                                found = true;
                                break;
                            }
                            l++;
                        }
                        if(!found)
                            sameAttributes = false;
                        k++;
                    }
                }
                if(sameAttributes) {
                    int newQuantity = productQuantities.get(i) + productQuantities.get(j);
                    productQuantities.set(i, newQuantity);
                    removeProduct(j);
                    continue; // size() has decreased; recheck same j index
                }
            }
            j++;
        }
        i++;
    }
}

InventoryManager InventoryManager::merge(const InventoryManager &inv1,
                                           const InventoryManager &inv2) {
    InventoryManager mergedInventory;
    int i = 0;
    while(i < inv1.size()) {
        mergedInventory.addProduct(inv1.getProductAttributes(i),
                                   inv1.getProductName(i),
                                   inv1.getProductQuantity(i));
        i++;
    }
    i = 0;
    while(i < inv2.size()) {
        mergedInventory.addProduct(inv2.getProductAttributes(i),
                                   inv2.getProductName(i),
                                   inv2.getProductQuantity(i));
        i++;
    }
    mergedInventory.removeDuplicates();
    return mergedInventory;
}

void InventoryManager::split(InventoryManager &section1,
                               InventoryManager &section2,
                               double ratio) const {
    int firstSectionSize = ceil(size() * ratio);
    int secondSectionSize = size() - firstSectionSize;
    
    if(firstSectionSize > size()) {
        firstSectionSize = size();
        secondSectionSize = 0;
    }
    
    section1 = InventoryManager();
    section2 = InventoryManager();
    
    int i = 0;
    while(i < firstSectionSize) {
        section1.addProduct(getProductAttributes(i),
                            getProductName(i),
                            getProductQuantity(i));
        i++;
    }
    while(i < size()) {
        section2.addProduct(getProductAttributes(i),
                            getProductName(i),
                            getProductQuantity(i));
        i++;
    }
}

List2D<InventoryAttribute> InventoryManager::getAttributesMatrix() const {
    return attributesMatrix;
}

List1D<string> InventoryManager::getProductNames() const {
    return productNames;
}

List1D<int> InventoryManager::getQuantities() const {
    return productQuantities;
}

string InventoryManager::toString() const {
    stringstream ss;
    ss << "InventoryManager[" << endl;
    ss << "  AttributesMatrix: " << attributesMatrix.toString() << "," << endl;
    ss << "  ProductNames: " << productNames.toString() << "," << endl;
    ss << "  Quantities: " << productQuantities.toString() << endl;
    ss << "]";
    return ss.str();
}

#endif
