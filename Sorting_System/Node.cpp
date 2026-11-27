/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Node.cpp
Description : Implements the Node class, including constructors and pointer management for linked list traversal
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "Node.h"

// Nodes start disconnected, and the list class is responsible for wiring them together
Node::Node(const Item& itemData)
{
    m_itemData = itemData;
    m_pPrev = nullptr;
    m_pNext = nullptr;
}

// Set the previous node pointer
void Node::SetPrev(Node* pPrev)
{
    m_pPrev = pPrev;
}

// Set the next node pointer
void Node::SetNext(Node* pNext)
{
    m_pNext = pNext;
}

// Return pointer to the previous node
Node* Node::GetPrev() const
{
    return m_pPrev;
}

// Return pointer to the next node
Node* Node::GetNext() const
{
    return m_pNext;
}

// Returns a reference to the stored item so it can be modified directly
Item& Node::GetItem()
{
    return m_itemData;
}

// Const version used when the item should not be modified
// read only access when working with const InventoryList objects
const Item& Node::GetItem() const
{
    return m_itemData;
}