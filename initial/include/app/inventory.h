#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include "list/XArrayList.h"
#include "list/DLinkedList.h"
#include <sstream>
#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>

using namespace std;

// -------------------- List1D --------------------
template <typename T>
class List1D
{
private:
    IList<T> *pList;

public:
    List1D();
    List1D(int num_elements);
    List1D(const T *array, int num_elements);
    List1D(const List1D<T> &other);
    virtual ~List1D();
    List1D<T> &operator=(const List1D<T> &other); 
    int size() const;
    T get(int index) const;
    void set(int index, T value);
    void add(const T &value);
    string toString() const;
    //thêm
    void add(int index ,const T &value);
    void removeAt(int index); 

    template <typename U>
    friend ostream &operator<<(ostream &os, const List1D<T> &list);
};

// -------------------- List2D --------------------
template <typename T>
class List2D
{
private:
    IList<IList<T> *> *pMatrix;

public:
    List2D();
    List2D(List1D<T> *array, int num_rows);
    List2D(const List2D<T> &other);
    virtual ~List2D();
    List2D<T> &operator=(const List2D<T> &other);
    void removeAt(int index); //thêm
    int rows() const;
    void setRow(int rowIndex, const List1D<T> &row);
    T get(int rowIndex, int colIndex) const;
    List1D<T> getRow(int rowIndex) const;
    string toString() const;

    template <typename U>
    friend ostream &operator<<(ostream &os, const List2D<T> &matrix);
};

struct InventoryAttribute
{
    string name;
    double value;
    //! thêm
    InventoryAttribute() : name(""), value(0.0) {}  // Constructor mặc định
    InventoryAttribute(const string &name, double value) : name(name), value(value) {}
    string toString() const { return name + ": " + to_string(value); }
    //! thêm
     // Định nghĩa toán tử so sánh ==
     bool operator==(const InventoryAttribute& other) const {
        return name == other.name && value == other.value;
    }
      // Toán tử in ra ostream
      friend std::ostream &operator<<(std::ostream &os, const InventoryAttribute &attr) {
        return os << attr.toString();
    }
};

// -------------------- InventoryManager --------------------
class InventoryManager
{
private:
    List2D<InventoryAttribute> attributesMatrix;
    List1D<string> productNames;
    List1D<int> quantities;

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

    List1D<string> query(string attributeName, const double &minValue,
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
List1D<T>::List1D()
{
    // TODO
    pList = new XArrayList<T>(); // Assuming XArrayList is a concrete implementation of IList
}

template <typename T>
List1D<T>::List1D(int num_elements)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++)
    {
        pList->add(T()); // Add default-constructed elements
    }
}

template <typename T>
List1D<T>::List1D(const T *array, int num_elements)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++)
    {
        pList->add(array[i]);
    }
}

template <typename T>
List1D<T>::List1D(const List1D<T> &other)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < other.size(); i++)
    {
        pList->add(other.get(i));
    }
}

template <typename T>
List1D<T>::~List1D()
{
    // TODO
    delete pList; // Free the memory allocated for the list
}

template <typename T>
List1D<T> &List1D<T>::operator=(const List1D<T> &other)
{
    if (this != &other) // Check for self-assignment
    {
        delete pList; // Free the existing list

        // Create a new list and copy elements from the other list
        pList = new XArrayList<T>();
        for (int i = 0; i < other.size(); i++)
        {
            pList->add(other.get(i));
        }
    }
    return *this; // Return *this to allow chained assignment
}

template <typename T>
int List1D<T>::size() const
{
    // TODO
    return pList->size(); // Delegate to the underlying list
}

template <typename T>
T List1D<T>::get(int index) const
{
    // TODO
    if (index < 0 || index >= size())
    {
        throw out_of_range("Index is out of range!");
    }
    return pList->get(index);
}

template <typename T>
void List1D<T>::set(int index, T value)
{
    // TODO
    // Check if the index is valid
    if (index < 0 || index > size()) // Allow index == size() for appending
    {
        throw out_of_range("Index is out of range!");
    }

    if (index == size())
    {
        // If index == size(), append the value to the list
        pList->add(value);
    }
    else
    {
        // Otherwise, replace the value at the specified index
        pList->removeAt(index); // Assuming `removeAt` removes an element at a specific index
        pList->add(index, value); // Assuming `add(index, value)` inserts at a specific index
    }
}

template <typename T>
void List1D<T>::add(const T &value)
{
    // TODO
    pList->add(value);
}

template <typename T>
string List1D<T>::toString() const
{
    // TODO
    stringstream ss;
    ss << "[";
    for (int i = 0; i < size(); i++)
    {
        ss << get(i);
        if (i < size() - 1)
        {
            ss << ", ";
        }
    }
    ss << "]";
    return ss.str();
}

template <typename T>
ostream &operator<<(ostream &os, const List1D<T> &list)
{
    // TODO
    os << list.toString();
    return os;
}

template <typename T>
void List1D<T> :: removeAt(int index)
{
    //TODO
    if (index < 0 || index >= size()) {
        throw std::out_of_range("Index is out of range!");
    }
    pList->removeAt(index);
}

template <typename T>
void List1D<T>::add(int index, const T &value)
{
    // TODO
    if (index < 0 || index > size()) {
        throw std::out_of_range("Index is out of range!");
    }
    pList->add(index, value);
}

// -------------------- List2D Method Definitions --------------------
template <typename T>
List2D<T>::List2D()
{
    // TODO
    pMatrix = new XArrayList<IList<T> *>(); // Assuming XArrayList is a concrete implementation of IList
}

template <typename T>
List2D<T> &List2D<T>::operator=(const List2D<T> &other)
{
    // TODO
    if (this != &other) // Check for self-assignment
    {
        // Free the existing matrix
        for (int i = 0; i < pMatrix->size(); i++)
        {
            delete pMatrix->get(i); // Free each row
        }
        delete pMatrix; // Free the matrix itself

        // Create a new matrix and copy elements from the other matrix
        pMatrix = new XArrayList<IList<T> *>();
        for (int i = 0; i < other.rows(); i++)
        {
            IList<T> *otherRow = other.pMatrix->get(i);
            XArrayList<T> *newRow = new XArrayList<T>();
            for (int j = 0; j < otherRow->size(); j++)
            {
                newRow->add(otherRow->get(j));
            }
            pMatrix->add(newRow);
        }
    }
    return *this; // Return *this to allow chained assignment
}

template <typename T>
List2D<T>::List2D(List1D<T> *array, int num_rows)
{
    // TODO
      // Initialize the matrix
      pMatrix = new XArrayList<IList<T> *>();
      for (int i = 0; i < num_rows; i++)
      {
          // Create a new row by copying elements from the input List1D
          XArrayList<T> *row = new XArrayList<T>();
          for (int j = 0; j < array[i].size(); j++)
          {
              row->add(array[i].get(j)); // Use the public `get` method of List1D
          }
          pMatrix->add(row); // Add the new row to the matrix
      }
}

template <typename T>
List2D<T>::List2D(const List2D<T> &other)
{
    // TODO
    // Initialize the matrix
   pMatrix = new XArrayList<IList<T> *>();
   for (int i = 0; i < other.rows(); i++)
   {
       // Get the row from the other matrix
       IList<T> *otherRow = other.pMatrix->get(i);

       // Create a new row and copy elements from the other row
       XArrayList<T> *newRow = new XArrayList<T>();
       for (int j = 0; j < otherRow->size(); j++)
       {
           newRow->add(otherRow->get(j)); // Copy each element
       }
       // Add the new row to the matrix
       pMatrix->add(newRow);
   }
}

template <typename T>
List2D<T>::~List2D()
{
    // TODO
    for (int i = 0; i < pMatrix->size(); i++)
    {
        delete pMatrix->get(i); // Free each row
    }
    delete pMatrix; // Free the matrix itself
}

template <typename T>
int List2D<T>::rows() const
{
    // TODO
    return pMatrix->size(); // Return the number of rows
}

template <typename T>
void List2D<T>::setRow(int rowIndex, const List1D<T> &row)
{
    // TODO
    // Check if the index is valid
    if (rowIndex < 0 || rowIndex > rows())
    {
        throw out_of_range("Index is out of range!");
    }

    // Dynamically add empty rows if the index is equal to the current number of rows
    while (rowIndex >= rows())
    {
        pMatrix->add(new XArrayList<T>()); // Add an empty row
    }

    // Create a new row by copying elements from the input List1D
    XArrayList<T> *newRow = new XArrayList<T>();
    for (int i = 0; i < row.size(); i++)
    {
        newRow->add(row.get(i)); // Use the public `get` method of List1D
    }

    // Free the old row and set the new row
    delete pMatrix->get(rowIndex);
    pMatrix->removeAt(rowIndex);  // Remove the old row from the matrix
    pMatrix->add(rowIndex, newRow); // Add the new row at the specified index
}

template <typename T>
T List2D<T>::get(int rowIndex, int colIndex) const
{
    // TODO
    if (rowIndex < 0 || rowIndex >= rows())
    {
        throw out_of_range("Index is out of range!");
    }
    return pMatrix->get(rowIndex)->get(colIndex); // Get the value at (rowIndex, colIndex)
}

template <typename T>
List1D<T> List2D<T>::getRow(int rowIndex) const
{
    // TODO
    if (rowIndex < 0 || rowIndex >= rows()) {
        throw std::out_of_range("Index is out of range!");
    }
    IList<T>* row = pMatrix->get(rowIndex); //lấy thông tin của hàng đó ra
    List1D<T> result; // lấy dữ liệu từ rơư r gáng vào 1 mảng 1 d
    for (int i = 0; i<row->size();i++){
        result.add(row->get(i));// dấu -> là lấy 1 hàm từ file khác, dâu . lấy hàm từ file nàynày
    }
    return result;
}

template <typename T>
string List2D<T>::toString() const
{
    // TODO
    stringstream ss;
    ss << "[";
    for (int i = 0; i < rows(); i++)
    {
        // Convert each row to a List1D and call its toString method
        List1D<T> row = getRow(i);
        ss << row.toString();
        if (i < rows() - 1)
        {
            ss << ", ";
        }
    }
    ss << "]";
    return ss.str();
}

template <typename T>
ostream &operator<<(ostream &os, const List2D<T> &matrix)
{
    // TODO
    os << matrix.toString();
    return os;
}

template <typename T>
void List2D<T>::removeAt(int index)
{
    //TODO
    if (index < 0 || index >= rows()) {
        throw std::out_of_range("Index is out of range!");
    }
    delete pMatrix->get(index);
    pMatrix->removeAt(index);
}


// -------------------- InventoryManager Method Definitions --------------------
InventoryManager::InventoryManager()
{
    // TODO
    this->attributesMatrix = List2D<InventoryAttribute>();
    this->productNames = List1D<string>();
    this->quantities = List1D<int>();
}

InventoryManager::InventoryManager(const List2D<InventoryAttribute> &matrix,
                                   const List1D<string> &names,
                                   const List1D<int> &quantities)
{
    // TODO
    this->attributesMatrix = matrix;
    this->productNames = names;
    this->quantities = quantities;
}

InventoryManager::InventoryManager(const InventoryManager &other)
{
    // TODO
    this->attributesMatrix = other.attributesMatrix;
    this->productNames = other.productNames;
    this->quantities = other.quantities;
}

int InventoryManager::size() const
{
    // TODO
    return productNames.size();
}

List1D<InventoryAttribute> InventoryManager::getProductAttributes(int index) const
{
    // TODO
    if (index < 0 || index >= size())
    {
        throw out_of_range("Index is invalid!");
    }
    return attributesMatrix.getRow(index);
}

string InventoryManager::getProductName(int index) const
{
    // TODO
    if (index < 0 || index >= size())
    {
        throw out_of_range("Index is invalid!");
    }
    return productNames.get(index);
}

int InventoryManager::getProductQuantity(int index) const
{
    // TODO
    if (index < 0 || index >= size())
    {
        throw out_of_range("Index is invalid!");
    }
    return quantities.get(index);
}

void InventoryManager::updateQuantity(int index, int newQuantity)
{
    // TODO
    if (index < 0 || index >= size())
    {
        throw out_of_range("Index is invalid!");
    }
    quantities.set(index, newQuantity);
}

void InventoryManager::addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity)
{
    // TODO
    attributesMatrix.setRow(attributesMatrix.rows(), attributes);
    productNames.add(name);
    quantities.add(quantity);
}

void InventoryManager::removeProduct(int index)
{
    // TODO
    // Kiểm tra chỉ số hợp lệ
    if (index < 0 || index >= size())
    {
        throw out_of_range("Index is invalid!");
    }

    // Tạo các danh sách mới để lưu trữ các phần tử không bị xóa
    List2D<InventoryAttribute> newAttributesMatrix;
    List1D<string> newProductNames;
    List1D<int> newQuantities;

    // Sao chép các phần tử không bị xóa vào danh sách mới
    for (int i = 0; i < size(); i++)
    {
        if (i != index) // Bỏ qua phần tử tại vị trí index
        {
            newAttributesMatrix.setRow(newAttributesMatrix.rows(), attributesMatrix.getRow(i));
            newProductNames.add(productNames.get(i));
            newQuantities.add(quantities.get(i));
        }
    }

    // Gán lại các danh sách mới cho các thuộc tính của InventoryManager
    attributesMatrix = newAttributesMatrix;
    productNames = newProductNames;
    quantities = newQuantities;
}

List1D<string> InventoryManager::query(string attributeName, const double &minValue,
                                       const double &maxValue, int minQuantity, bool ascending) const
{
    // TODO
    List1D<string> result;
    List1D<double> sortVal;
    List1D<int> sortQty;
    List1D<int> originalIndex; // Lưu chỉ số ban đầu để đảm bảo tính ổn định

    // Lọc các sản phẩm thỏa mãn điều kiện
    for (int i = 0; i < size(); i++) {
        List1D<InventoryAttribute> attrs = getProductAttributes(i);
        int qty = getProductQuantity(i);
        double attributeVal = 0.0;

        if (qty >= minQuantity) {
            for (int j = 0; j < attrs.size(); j++) {
                if (attrs.get(j).name == attributeName) {
                    attributeVal = attrs.get(j).value;
                    if (attributeVal >= minValue && attributeVal <= maxValue) {
                        result.add(getProductName(i));
                        sortQty.add(qty);
                        sortVal.add(attributeVal);
                        originalIndex.add(i); // Lưu chỉ số ban đầu
                    }
                }
            }
        }
    }

    // Sắp xếp bằng thuật toán chèn (insertion sort)
    for (int i = 1; i < result.size(); i++) {
        string currentName = result.get(i);
        double currentVal = sortVal.get(i);
        int currentQty = sortQty.get(i);
        int currentIndex = originalIndex.get(i);

        int j = i - 1;
        while (j >= 0 && 
               ((ascending && (sortVal.get(j) > currentVal || 
                              (sortVal.get(j) == currentVal && sortQty.get(j) > currentQty) ||
                              (sortVal.get(j) == currentVal && sortQty.get(j) == currentQty && originalIndex.get(j) > currentIndex))) ||
                (!ascending && (sortVal.get(j) < currentVal || 
                               (sortVal.get(j) == currentVal && sortQty.get(j) < currentQty) ||
                               (sortVal.get(j) == currentVal && sortQty.get(j) == currentQty && originalIndex.get(j) < currentIndex))))) {
            // Dịch các phần tử sang phải
            result.set(j + 1, result.get(j));
            sortVal.set(j + 1, sortVal.get(j));
            sortQty.set(j + 1, sortQty.get(j));
            originalIndex.set(j + 1, originalIndex.get(j));
            j--;
        }

        // Đặt phần tử hiện tại vào đúng vị trí
        result.set(j + 1, currentName);
        sortVal.set(j + 1, currentVal);
        sortQty.set(j + 1, currentQty);
        originalIndex.set(j + 1, currentIndex);
    }

    return result;
}

void InventoryManager::removeDuplicates()
{
    // TODO
    // Tạo các danh sách mới để lưu trữ các sản phẩm không trùng lặp
    // Tạo các danh sách mới để lưu trữ các sản phẩm không trùng lặp
      int n = size();
      for (int i = 0; i < n; i++) {
          for (int j = i + 1; j < n; ) {
              if(getProductName(i) == getProductName(j) &&
                 getProductAttributes(i).toString() == getProductAttributes(j).toString())
              {
                  int newQty = getProductQuantity(i) + getProductQuantity(j);
                  updateQuantity(i, newQty);
                  removeProduct(j);
                  n--;  // list size decreases
              } else {
                  j++;
              }
          }
      }    
}
InventoryManager InventoryManager::merge(const InventoryManager &inv1,
                                         const InventoryManager &inv2)
{
    // TODO
    InventoryManager merged;
    for (int i = 0; i < inv1.size(); i++)
    {
    merged.addProduct(inv1.getProductAttributes(i), inv1.getProductName(i), inv1.getProductQuantity(i));
    }

    for (int i = 0; i < inv2.size(); i++)
    {
    merged.addProduct(inv2.getProductAttributes(i), inv2.getProductName(i), inv2.getProductQuantity(i));
    }
    return merged;
}

void InventoryManager::split(InventoryManager &section1,
                             InventoryManager &section2,
                             double ratio) const
{
    // TODO
    if (ratio < 0)
    {
        ratio = 0;
    }
    else if (ratio > 1)
    {
        ratio = 1;
    }
    int totalsize =size();
    int size1 =static_cast<int>((totalsize*ratio)+0.999999999); 
    int size2 =totalsize-size1;
    section1 =InventoryManager();
    section2=InventoryManager();
    for(int i=0;i<size1;++i){
        section1.addProduct(attributesMatrix.getRow(i) ,productNames.get(i),quantities.get(i));
    }
    for(int i=size1;i<totalsize;++i){
        section2.addProduct(attributesMatrix.getRow(i) ,productNames.get(i),quantities.get(i));
    }
}

List2D<InventoryAttribute> InventoryManager::getAttributesMatrix() const
{
    // TODO
    return attributesMatrix;
}

List1D<string> InventoryManager::getProductNames() const
{
    // TODO
    return productNames;
}

List1D<int> InventoryManager::getQuantities() const
{
    // TODO
    return quantities;
}

string InventoryManager::toString() const
{
    // TODO
    stringstream ss;
    ss << "InventoryManager[\n";

    // AttributesMatrix
    ss << "  AttributesMatrix: [";
    for (int i = 0; i < size(); i++)
    {
        ss << "[";
        List1D<InventoryAttribute> attributes = getProductAttributes(i);
        for (int j = 0; j < attributes.size(); j++)
        {
            ss << attributes.get(j);
            if (j < attributes.size() - 1)
            {
                ss << ", ";
            }
        }
        ss << "]";
        if (i < size() - 1)
        {
            ss << ", ";
        }
    }
    ss << "],\n";

    // ProductNames
    ss << "  ProductNames: [";
    for (int i = 0; i < size(); i++)
    {
        ss << getProductName(i);
        if (i < size() - 1)
        {
            ss << ", ";
        }
    }
    ss << "],\n";

    // Quantities
    ss << "  Quantities: [";
    for (int i = 0; i < size(); i++)
    {
        ss << getProductQuantity(i);
        if (i < size() - 1)
        {
            ss << ", ";
        }
    }
    ss << "]\n";

    ss << "]";
    return ss.str();
}

#endif /* INVENTORY_MANAGER_H */
