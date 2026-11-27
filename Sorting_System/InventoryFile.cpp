/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : InventoryFile.cpp
Description : Implements file input/output operations for reading and writing inventory data
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "InventoryFile.h"
#include <fstream>

// Loads inventory data from the supplied text file
bool InventoryFile::LoadFromFile(std::string strFilePath, InventoryList& inventoryList)
{
    std::ifstream inputFile(strFilePath);

    // If the file cannot be opened, fail early
    if (!inputFile.is_open())
    {
        return false;
    }

    // Clear existing data so the file fully replaces the current inventory
    inventoryList.Clear();

    std::string strLine;

    // Skip the header line because the first line is not actual item data
    std::getline(inputFile, strLine);

    while (std::getline(inputFile, strLine))
    {
        if (strLine.empty())
        {
            continue;
        }

        // Find each delimiter position to split the line into 4 parts
        size_t iFirstSplit = strLine.find(" // ");
        size_t iSecondSplit = strLine.find(" // ", iFirstSplit + 4);
        size_t iThirdSplit = strLine.find(" // ", iSecondSplit + 4);

        // If any delimiter is missing, skip the line
        if (iFirstSplit == std::string::npos ||
            iSecondSplit == std::string::npos ||
            iThirdSplit == std::string::npos)
        {
            continue;
        }

        // Extract each field using substring ranges
        std::string strName = strLine.substr(0, iFirstSplit);
        std::string strType = strLine.substr(iFirstSplit + 4, iSecondSplit - (iFirstSplit + 4));
        std::string strPrice = strLine.substr(iSecondSplit + 4, iThirdSplit - (iSecondSplit + 4));
        std::string strQuantity = strLine.substr(iThirdSplit + 4);

        // Convert text fields into the correct data types
        // If numeric conversion fails, skip the bad line instead of crashing
        try
        {
            ItemType eItemType = Item::StringToItemType(strType);
            float fPrice = std::stof(strPrice);
            int iQuantity = std::stoi(strQuantity);

            // Build the item and append it to preserve file order
            Item newItem(strName, eItemType, fPrice, iQuantity);
            inventoryList.AddToEnd(newItem);
        }
        catch (...)
        {
            continue;
        }
    }

    inputFile.close();
    return true;
}

// Saves the current inventory list back out in the required format
bool InventoryFile::SaveToFile(std::string strFilePath, const InventoryList& inventoryList)
{
    std::ofstream outputFile(strFilePath);

    // Fail if the file cannot be opened for writing
    if (!outputFile.is_open())
    {
        return false;
    }

    // Write the header so the file can be reloaded later
    outputFile << "NAME // TYPE // PRICE // QUANTITY" << std::endl;

    // Walk the list using pointers
    Node* pCurrent = inventoryList.GetNodeAtIndex(0);

    while (pCurrent != nullptr)
    {
        const Item& currentItem = pCurrent->GetItem();

        outputFile << currentItem.GetName() << " // "
            << Item::ItemTypeToString(currentItem.GetItemType()) << " // "
            << currentItem.GetPrice() << " // "
            << currentItem.GetQuantity() << std::endl;

        // Move to the next node in the sequence
        pCurrent = pCurrent->GetNext();
    }

    outputFile.close();
    return true;
}