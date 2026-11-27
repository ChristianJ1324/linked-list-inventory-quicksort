/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : InventoryMenu.h
Description : Declares the InventoryMenu class responsible for user interaction, menu display, and input handling.
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once
#include "InventoryList.h"

class InventoryMenu
{
private:
    InventoryList m_inventoryList; // The inventory the user interacts with through the menu
    bool m_bIsRunning;             // Controls the main menu loop so the program stays open until exit

public:
    InventoryMenu();

    void SetupConsole();
    void CentreConsole();
    void CentreText(const std::string& strText) const; // helper function for padding

    // The main menu
    // show menu, read the users choice, then hand off
    void Run();
    void DisplayMenu() const;
    void HandleChoice(char cChoice);



    // Helpers for menu actions, easier to follow and debug
    void ProcessDisplay();
    void ProcessSort();
    void ProcessAddItem();
    void ProcessDeleteItem();
    void ProcessEditItem();
    void ProcessLoadFile();
    void ProcessSaveFile();
};