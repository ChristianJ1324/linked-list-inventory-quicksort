/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : InventoryList.cpp
Description : Implements the InventoryList class, including list operations, node management, and quicksort functionality.
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "InventoryList.h"
#include <iostream>

// Initialize an empty list with no nodes
InventoryList::InventoryList()
{
    m_pHead = nullptr;
    m_pTail = nullptr;
    m_iCount = 0;
}

// using clear so all allocated nodes get cleaned up in one place
InventoryList::~InventoryList()
{
    Clear();
}

// Deletes all nodes in the list and reset list back to empty
// stores the next node before deleting the current one
void InventoryList::Clear()
{
    Node* pCurrentNode = m_pHead;
    Node* pNextNode = nullptr;

    while (pCurrentNode != nullptr)
    {
        pNextNode = pCurrentNode->GetNext();
        delete pCurrentNode;
        pCurrentNode = pNextNode;
    }

    m_pHead = nullptr;
    m_pTail = nullptr;
    m_iCount = 0;
}

// Simple helper to check whether the list has any nodes in it
bool InventoryList::IsEmpty() const
{
    return m_pHead == nullptr;
}

// Returns the current number of items in the list
int InventoryList::GetCount() const
{
    return m_iCount;
}

// Insert a new node at the front of the list
// If the list is empty, head and tail both become the new node
bool InventoryList::AddToStart(const Item& itemData)
{
    Node* pNewNode = new Node(itemData);

    if (pNewNode == nullptr)
    {
        return false;
    }

    if (IsEmpty())
    {
        m_pHead = pNewNode;
        m_pTail = pNewNode;
    }
    else
    {
        pNewNode->SetNext(m_pHead);
        m_pHead->SetPrev(pNewNode);
        m_pHead = pNewNode;
    }

    m_iCount++;
    return true;
}

// Insert a new node at the end of the list
// Keeping a tail pointer means theres no need to traverse the whole list to append
bool InventoryList::AddToEnd(const Item& itemData)
{
    Node* pNewNode = new Node(itemData);

    if (pNewNode == nullptr)
    {
        return false;
    }

    if (IsEmpty())
    {
        m_pHead = pNewNode;
        m_pTail = pNewNode;
    }
    else
    {
        pNewNode->SetPrev(m_pTail);
        m_pTail->SetNext(pNewNode);
        m_pTail = pNewNode;
    }

    m_iCount++;
    return true;
}

// Returns the node at a given index by walking forward from the head
// kept this as a simple linear traversal since im not too sure about direct indexing in a linked list
Node* InventoryList::GetNodeAtIndex(int iIndex) const
{
    if (iIndex < 0 || iIndex >= m_iCount)
    {
        return nullptr;
    }

    Node* pCurrentNode = m_pHead;
    int iCurrentIndex = 0;

    while (pCurrentNode != nullptr)
    {
        if (iCurrentIndex == iIndex)
        {
            return pCurrentNode;
        }

        pCurrentNode = pCurrentNode->GetNext();
        iCurrentIndex++;
    }

    return nullptr;
}

// Insert a new node at any valid position in the list
// I reuse AddToStart and AddToEnd for the edge cases so the pointer logic stays in one place
bool InventoryList::AddAtIndex(const Item& itemData, int iIndex)
{
    if (iIndex < 0 || iIndex > m_iCount)
    {
        return false;
    }

    if (iIndex == 0)
    {
        return AddToStart(itemData);
    }

    if (iIndex == m_iCount)
    {
        return AddToEnd(itemData);
    }

    Node* pNodeAtIndex = GetNodeAtIndex(iIndex);
    Node* pPreviousNode = pNodeAtIndex->GetPrev();
    Node* pNewNode = new Node(itemData);

    if (pNewNode == nullptr)
    {
        return false;
    }

    pNewNode->SetPrev(pPreviousNode);
    pNewNode->SetNext(pNodeAtIndex);

    pPreviousNode->SetNext(pNewNode);
    pNodeAtIndex->SetPrev(pNewNode);

    m_iCount++;
    return true;
}

// Traverse the list and return the first node with a matching item name
// Stops as soon as a match is found
Node* InventoryList::FindNodeByName(std::string strName) const
{
    Node* pCurrentNode = m_pHead;

    while (pCurrentNode != nullptr)
    {
        if (pCurrentNode->GetItem().GetName() == strName)
        {
            return pCurrentNode;
        }

        pCurrentNode = pCurrentNode->GetNext();
    }

    return nullptr;
}

// Print the inventory from head to tail using forward traversal
void InventoryList::DisplayListForward() const
{
    if (IsEmpty())
    {
        std::cout << "Inventory is empty." << std::endl;
        return;
    }

    Node* pCurrentNode = m_pHead;
    int iIndex = 0;

    std::cout << "Index | Name | Type | Price | Quantity" << std::endl;
    std::cout << "---------------------------------------" << std::endl;

    while (pCurrentNode != nullptr)
    {
        std::cout << iIndex << " | ";
        pCurrentNode->GetItem().Display();

        pCurrentNode = pCurrentNode->GetNext();
        iIndex++;
    }
}

// Internal helper to handle all pointer rewiring when removing a node
// RemoveAtIndex and RemoveByName can both reuse the same safe removal logic
void InventoryList::InternalRemoveNode(Node* pNode)
{
    // Safety check in case a nullptr pointer is passed in by mistake
    if (pNode == nullptr)
    {
        return;
    }

    // Only node in the list, so removing it leaves the list empty
    if (m_pHead == m_pTail)
    {
        m_pHead = nullptr;
        m_pTail = nullptr;
    }
    // Removing the head means moving head forward and clearing the new head's prev link
    else if (pNode == m_pHead)
    {
        m_pHead = m_pHead->GetNext();
        m_pHead->SetPrev(nullptr);
    }
    // Removing the tail means moving tail backward and clearing the new tail's next link
    else if (pNode == m_pTail)
    {
        m_pTail = m_pTail->GetPrev();
        m_pTail->SetNext(nullptr);
    }
    // Middle case, reconnect the nodes on either side and bypass the removed node
    else
    {
        Node* pPrev = pNode->GetPrev();
        Node* pNext = pNode->GetNext();

        pPrev->SetNext(pNext);
        pNext->SetPrev(pPrev);
    }

    delete pNode;
    m_iCount--;
}

// Find the node at the given index, then pass it to the internal remove helper
bool InventoryList::RemoveAtIndex(int iIndex)
{
    Node* pNode = GetNodeAtIndex(iIndex);

    if (pNode == nullptr)
    {
        return false;
    }

    InternalRemoveNode(pNode);
    return true;
}

// Find the first matching node by name, then pass it to the same internal remove helper
bool InventoryList::RemoveByName(std::string strName)
{
    Node* pNode = FindNodeByName(strName);

    if (pNode == nullptr)
    {
        return false;
    }

    InternalRemoveNode(pNode);
    return true;
}

// Replace the item at a given index with a fully built item
// I chose full assignment here instead of calling setters since it is cleaner and avoids partial updates
bool InventoryList::UpdateItemAtIndex(int iIndex, const Item& newData)
{
    Node* pNode = GetNodeAtIndex(iIndex);

    if (pNode == nullptr)
    {
        return false;
    }

    pNode->GetItem() = newData;
    return true;
}

// Same idea as above, but using name lookup instead of index lookup
bool InventoryList::UpdateItemByName(std::string strName, const Item& newData)
{
    Node* pNode = FindNodeByName(strName);

    if (pNode == nullptr)
    {
        return false;
    }

    pNode->GetItem() = newData;
    return true;
}

// Swaps the item data inside two nodes
void InventoryList::SwapItemData(Node* pLeft, Node* pRight)
{
    if (pLeft == nullptr || pRight == nullptr)
    {
        return;
    }

    Item tempItem = pLeft->GetItem();
    pLeft->GetItem() = pRight->GetItem();
    pRight->GetItem() = tempItem;
}

// Compares two items based on the category and order
bool InventoryList::CompareItems(const Item& leftItem, const Item& rightItem, SortCategory eField, SortOrder eOrder) const
{
    bool isLessThan = false;
    bool isEqual = false;

    // Compare the specific fields
    switch (eField)
    {
    case SORT_NAME:
        isLessThan = leftItem.GetName() < rightItem.GetName();
        isEqual = leftItem.GetName() == rightItem.GetName();
        break;

    case SORT_TYPE:
        isLessThan = leftItem.GetItemType() < rightItem.GetItemType();
        isEqual = leftItem.GetItemType() == rightItem.GetItemType();
        break;

    case SORT_PRICE:
        isLessThan = leftItem.GetPrice() < rightItem.GetPrice();
        isEqual = leftItem.GetPrice() == rightItem.GetPrice();
        break;

    default: // defaults to quantity
        isLessThan = leftItem.GetQuantity() < rightItem.GetQuantity();
        isEqual = leftItem.GetQuantity() == rightItem.GetQuantity();
        break;
    }

    // determine the result based on order
    if (eOrder == SORT_ASCENDING)
    {
        return isLessThan || isEqual;
    }
    else
    {
        return !isLessThan;
    }
}

// rearranges list data so items smaller than the pivot move to the front
Node* InventoryList::OrganizeByPivot(Node* pLow, Node* pHigh, SortCategory eField, SortOrder eOrder)
{
    Node* pBoundary = pLow->GetPrev();

    // scan the list from the start up to the pivot (pHigh)
    for (Node* pCurrent = pLow; pCurrent != pHigh; pCurrent = pCurrent->GetNext())
    {
        // if the current item belongs before the pivot or not
        if (CompareItems(pCurrent->GetItem(), pHigh->GetItem(), eField, eOrder))
        {
            // move the boundary forward to make room for a smaller item
            if (pBoundary == nullptr)
            {
                pBoundary = pLow;
            }
            else
            {
                pBoundary = pBoundary->GetNext();
            }

            // swap the smaller item into its new position
            SwapItemData(pBoundary, pCurrent);
        }
    }

    // place the pivot into its final sorted position between the two groups
    if (pBoundary == nullptr)
    {
        pBoundary = pLow;
    }
    else
    {
        pBoundary = pBoundary->GetNext();
    }

    SwapItemData(pBoundary, pHigh);

    // return the pivot's new location to guide the next split
    return pBoundary;
}

// recursively divides and sorts the list using quicksort
void InventoryList::QuickSort(Node* pLow, Node* pHigh, SortCategory eField, SortOrder eOrder)
{
    // base case: stop if the segment is empty or has only one node
    if (pHigh == nullptr || pLow == nullptr || pLow == pHigh || pLow == pHigh->GetNext())
    {
        return;
    }

    // partition the data and get the resulting pivot position
    Node* pPivot = OrganizeByPivot(pLow, pHigh, eField, eOrder);

    // Sort the items before and after the pivot
    QuickSort(pLow, pPivot->GetPrev(), eField, eOrder);
    QuickSort(pPivot->GetNext(), pHigh, eField, eOrder);
}

// Entry points for each of our sorting modes
void InventoryList::QuickSortByNameAscending()
{
    if (IsEmpty() || m_pHead == m_pTail)
    {
        return;
    }

    QuickSort(m_pHead, m_pTail, SORT_NAME, SORT_ASCENDING);
}

void InventoryList::QuickSortByNameDescending()
{
    if (IsEmpty() || m_pHead == m_pTail)
    {
        return;
    }

    QuickSort(m_pHead, m_pTail, SORT_NAME, SORT_DESCENDING);
}

void InventoryList::QuickSortByPriceAscending()
{
    if (IsEmpty() || m_pHead == m_pTail)
    {
        return;
    }

    QuickSort(m_pHead, m_pTail, SORT_PRICE, SORT_ASCENDING);
}

void InventoryList::QuickSortByPriceDescending()
{
    if (IsEmpty() || m_pHead == m_pTail)
    {
        return;
    }

    QuickSort(m_pHead, m_pTail, SORT_PRICE, SORT_DESCENDING);
}

void InventoryList::QuickSortByQuantityAscending()
{
    if (IsEmpty() || m_pHead == m_pTail)
    {
        return;
    }

    QuickSort(m_pHead, m_pTail, SORT_QUANTITY, SORT_ASCENDING);
}

void InventoryList::QuickSortByQuantityDescending()
{
    if (IsEmpty() || m_pHead == m_pTail)
    {
        return;
    }

    QuickSort(m_pHead, m_pTail, SORT_QUANTITY, SORT_DESCENDING);
}

void InventoryList::QuickSortByTypeAscending()
{
    if (IsEmpty() || m_pHead == m_pTail)
    {
        return;
    }

    QuickSort(m_pHead, m_pTail, SORT_TYPE, SORT_ASCENDING);
}

void InventoryList::QuickSortByTypeDescending()
{
    if (IsEmpty() || m_pHead == m_pTail)
    {
        return;
    }

    QuickSort(m_pHead, m_pTail, SORT_TYPE, SORT_DESCENDING);
}