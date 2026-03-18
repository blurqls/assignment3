#include <iostream>
#include <string>
#include "Inven.h"

using namespace std;


int main() {
    // 1. 작은 용량(2)으로 시작해서 자동 확장 테스트
    Inventory<Item> myInven(2);
    myInven.AddItem(Item("비싼 물약", 5000));
    myInven.AddItem(Item("녹슨 단검", 100));
    myInven.AddItem(Item("가죽 갑옷", 1500)); // 여기서 자동으로 Resize 호출됨

    myInven.PrintAllItems();

    // 2. 정렬 테스트
    myInven.SortItems(compareItemsByPrice);
    myInven.PrintAllItems();

    // 3. 복사 생성자 테스트 (깊은 복사)
    Inventory<Item> copiedInven = myInven;
    copiedInven.AddItem(Item("복사본 전용 아이템", 10));

    cout << "--- 원본 인벤토리 ---" << endl;
    myInven.PrintAllItems();
    cout << "--- 복사본 인벤토리 ---" << endl;
    copiedInven.PrintAllItems();

    return 0;
}