/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : InventoryList.h
Description : Declares the InventoryList class, a doubly linked list used to store and manage Item objects.
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once
#include "Node.h"

class InventoryList
{
private:
    Node* m_pHead;  // First node in the list
    Node* m_pTail;  // Last node
    int m_iCount;   // Total number of items

    // Internal helper to handle pointers when removing a node
    void InternalRemoveNode(Node* pNode);

    // SORTING CONFIGURATION, used by the shared quicksort helpers
    enum SortCategory
    {
        SORT_NAME,
        SORT_TYPE,
        SORT_PRICE,
        SORT_QUANTITY
    };

    enum SortOrder
    {
        SORT_ASCENDING,
        SORT_DESCENDING
    };

    // Internal helpers used for quicksort
    void SwapItemData(Node* pLeft, Node* pRight);
    bool CompareItems(const Item& leftItem, const Item& rightItem, SortCategory eField, SortOrder eOrder) const;
    Node* OrganizeByPivot(Node* pLow, Node* pHigh, SortCategory eField, SortOrder eOrder);
    void QuickSort(Node* pLow, Node* pHigh, SortCategory eField, SortOrder eOrder);

public:
    InventoryList();
    ~InventoryList();

    // List management
    void Clear();
    bool IsEmpty() const;
    int GetCount() const;

    // Methods to add new items into the list
    bool AddToStart(const Item& itemData);
    bool AddToEnd(const Item& itemData);
    bool AddAtIndex(const Item& itemData, int iIndex);

    // Methods to remove items by index or by name
    bool RemoveAtIndex(int iIndex);
    bool RemoveByName(std::string strName);

    // Helpers to find or access specific nodes
    Node* GetNodeAtIndex(int iIndex) const;
    Node* FindNodeByName(std::string strName) const;

    // Replace item data at a location using full object assignment
    bool UpdateItemAtIndex(int iIndex, const Item& newData);
    bool UpdateItemByName(std::string strName, const Item& newData);

    // Method to display the list
    void DisplayListForward() const;

    // Public sort entry points
    void QuickSortByNameAscending();
    void QuickSortByNameDescending();
    void QuickSortByPriceAscending();
    void QuickSortByPriceDescending();
    void QuickSortByQuantityAscending();
    void QuickSortByQuantityDescending();
    void QuickSortByTypeAscending();
    void QuickSortByTypeDescending();
};