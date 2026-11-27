/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Node.h
Description : Declares the Node class used in the doubly linked list to store Item data and link between nodes.
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once
#include "Item.h"

class Node
{
private:
    Item m_itemData;
    Node* m_pPrev;
    Node* m_pNext;

public:
    Node(const Item& itemData);

    // Accessors that lets the list connect nodes together and reach the stored item
    void SetPrev(Node* pPrev);
    void SetNext(Node* pNext);
    Node* GetPrev() const;
    Node* GetNext() const;
    Item& GetItem();
    const Item& GetItem() const;
};