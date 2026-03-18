#ifndef INVENTORY_H
#define INVENTORY_H

#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

class Item {
private:
    string name_;
    int price_;

public:
    // 초기화 리스트를 사용하여 명확하게 초기화
    Item() : name_("공백"), price_(0) {}
    Item(string name, int price) : name_(name), price_(price) {}

    void PrintInfo() const {
        cout << "[이름: " << name_ << ", 가격: " << price_ << "G]" << endl;
    }

    int GetPrice() const { return price_; }
};

// 중복 정의 오류 해결을 위해 inline 추가
inline bool compareItemsByPrice(const Item& a, const Item& b) {
    return a.GetPrice() < b.GetPrice();
}

template <typename T>
class Inventory {
private:
    T* pItems_;
    int capacity_;
    int size_;

    void Resize(int newCapacity) {
        T* pNewItems = new T[newCapacity];
        for (int i = 0; i < size_; ++i) {
            pNewItems[i] = pItems_[i];
        }
        delete[] pItems_;
        pItems_ = pNewItems;
        capacity_ = newCapacity;
    }

public:
    // 멤버 초기화 리스트 사용 (안전성 향상)
    Inventory(int capacity = 10) : size_(0) {
        capacity_ = (capacity <= 0) ? 1 : capacity;
        pItems_ = new T[capacity_];
    }

    Inventory(const Inventory<T>& other) : size_(other.size_), capacity_(other.capacity_) {
        pItems_ = new T[capacity_];
        for (int i = 0; i < size_; ++i) {
            pItems_[i] = other.pItems_[i];
        }
    }

    void Assign(const Inventory<T>& other) {
        if (this == &other) return;
        delete[] pItems_;

        capacity_ = other.capacity_;
        size_ = other.size_;
        pItems_ = new T[capacity_];
        for (int i = 0; i < size_; ++i) {
            pItems_[i] = other.pItems_[i];
        }
    }

    ~Inventory() {
        if (pItems_ != nullptr) {
            delete[] pItems_;
            pItems_ = nullptr;
        }
    }

    void AddItem(const T& item) {
        if (size_ >= capacity_) {
            Resize(capacity_ * 2);
        }
        pItems_[size_++] = item;
    }

    void RemoveLastItem() {
        if (size_ > 0) size_--;
    }

    void SortItems(bool (*compare)(const T&, const T&)) {
        if (size_ <= 1) return;
        std::sort(pItems_, pItems_ + size_, compare);
    }

    int GetSize() const { return size_; }
    int GetCapacity() const { return capacity_; }

    void PrintAllItems() const {
        cout << "--- 목록 (" << size_ << "/" << capacity_ << ") ---" << endl;
        if (size_ == 0) {
            cout << "비어있음" << endl;
        }
        else {
            for (int i = 0; i < size_; ++i) {
                cout << i + 1 << ". ";
                pItems_[i].PrintInfo();
            }
        }
        cout << "-----------------------" << endl;
    }
};

#endif