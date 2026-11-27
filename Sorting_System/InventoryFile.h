/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : InventoryFile.h
Description : Declares file handling functionality for loading and saving inventory data to and from text files.
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once
#include <string>
#include "InventoryList.h"

class InventoryFile
{
public:
    // Loads inventory from a file and saves it back out
    static bool LoadFromFile(std::string strFilePath, InventoryList& inventoryList);
    static bool SaveToFile(std::string strFilePath, const InventoryList& inventoryList);
};