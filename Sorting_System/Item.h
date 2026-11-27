/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Item.h
Description : Declares the Item class, representing an inventory item with name, type, price, and quantity.
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once
#include <string>
#include <iostream>

enum ItemType // List of categories we will be sorting through
{
    WEAPON,
    ARMOR,
    CONSUMABLE,
    UTILITY,
    UNKNOWN // Safety fallback incase an item does not have any valid values
};

class Item
{
private:
    std::string m_strName;
    ItemType m_eItemType;
    float m_fPrice;
    int m_iQuantity;

public:
    Item();
    Item(std::string strName, ItemType eItemType, float fPrice, int iQuantity); // Build our full items

    // Setters to edit an items data
    void SetName(std::string strName);
    void SetItemType(ItemType eItemType);
    void SetPrice(float fPrice);
    void SetQuantity(int iQuantity);

    // Getters to see an items data without modifying it
    std::string GetName() const;
    ItemType GetItemType() const;
    float GetPrice() const;
    int GetQuantity() const;

    void Display() const;

    // static helper functions that convert an enum to a string (and back again) 
    static std::string ItemTypeToString(ItemType eItemType);
    static ItemType StringToItemType(std::string strType);
};