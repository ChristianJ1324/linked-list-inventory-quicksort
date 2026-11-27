/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Item.cpp
Description : Implements the Item class, including constructors, accessors, and utility functions for item data.
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "Item.h"

// Default constructor builds a empty item
// set everyhthing to defaults so object is always valid even before being set
Item::Item()
{
    m_strName = "";
    m_eItemType = UNKNOWN;
    m_fPrice = 0.0f;
    m_iQuantity = 0;
}

// Full constructor builds a complete item in one step
// This is used when we already have all item data like loading from a file or menu input
Item::Item(std::string strName, ItemType eItemType, float fPrice, int iQuantity)
{
    m_strName = strName;
    m_eItemType = eItemType;
    m_fPrice = fPrice;
    m_iQuantity = iQuantity;
}

// Setters allow controlled modification of private data
void Item::SetName(std::string strName)
{
    m_strName = strName;
}

void Item::SetItemType(ItemType eItemType)
{
    m_eItemType = eItemType;
}

void Item::SetPrice(float fPrice)
{
    m_fPrice = fPrice;
}

void Item::SetQuantity(int iQuantity)
{
    m_iQuantity = iQuantity;
}

// Getters give read only access to item data without exposing internal members
std::string Item::GetName() const
{
    return m_strName;
}

ItemType Item::GetItemType() const
{
    return m_eItemType;
}

float Item::GetPrice() const
{
    return m_fPrice;
}

int Item::GetQuantity() const
{
    return m_iQuantity;
}

// Display prints the item in the same format used by the inventory list
// reuse ItemTypeToString so the enum is readable text
void Item::Display() const
{
    std::cout << m_strName << " | "
        << ItemTypeToString(m_eItemType) << " | "
        << m_fPrice << " | "
        << m_iQuantity << std::endl;
}

// Convert enum to string for display and saving to file
std::string Item::ItemTypeToString(ItemType eItemType)
{
    switch (eItemType)
    {
    case WEAPON:
        return "Weapon";
    case ARMOR:
        return "Armor";
    case CONSUMABLE:
        return "Consumable";
    case UTILITY:
        return "Utility";
    default:
        return "Unknown";
    }
}

// Convert string to enum when loading from file
//keep centralized so file and menu input both use the same conversion rules
ItemType Item::StringToItemType(std::string strType)
{
    if (strType == "Weapon") return WEAPON;
    if (strType == "Armor") return ARMOR;
    if (strType == "Consumable") return CONSUMABLE;
    if (strType == "Utility") return UTILITY;

    return UNKNOWN;
}