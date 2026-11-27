/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : InventoryMenu.cpp
Description : Implements the InventoryMenu class, including menu logic, input validation, and inventory operations.
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "InventoryMenu.h"
#include "InventoryFile.h"
#include <iostream>
#include <iomanip>
#include <windows.h>

InventoryMenu::InventoryMenu()
{
    m_bIsRunning = true;
}

void InventoryMenu::SetupConsole()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    if (hConsole == INVALID_HANDLE_VALUE)
    {
        return;
    }

    // First, make sure the window is small enough
    SMALL_RECT windowSize = { 0, 0, 99, 49 };
    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);

    // Then set the buffer size to at least match the window
    COORD bufferSize;
    bufferSize.X = 100;
    bufferSize.Y = 50;
    SetConsoleScreenBufferSize(hConsole, bufferSize);

    // Apply the final window size again
    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);
}

// Function to centre all of our text in the console
void InventoryMenu::CentreConsole()
{
    HWND hConsoleWindow = GetConsoleWindow();
    RECT windowRect;

    if (!hConsoleWindow || !GetWindowRect(hConsoleWindow, &windowRect))
    {
        return;
    }

    MoveWindow(
        hConsoleWindow,
        (GetSystemMetrics(SM_CXSCREEN) - (windowRect.right - windowRect.left)) / 2,
        (GetSystemMetrics(SM_CYSCREEN) - (windowRect.bottom - windowRect.top)) / 2,
        windowRect.right - windowRect.left,
        windowRect.bottom - windowRect.top,
        TRUE
    );
}

void InventoryMenu::CentreText(const std::string& strText) const
{
    const int iWindowWidth = 100;

    int iPadding = (iWindowWidth - strText.length()) / 2;
    if (iPadding < 0) iPadding = 0;

    std::cout << std::string(iPadding, ' ') << strText;
}

// Keep the menu visible until the user chooses to exit
void InventoryMenu::Run()
{
    char cChoice;

    while (m_bIsRunning)
    {
        system("cls");
        DisplayMenu();
        ProcessDisplay();

        CentreText("Enter your choice: ");
        std::cin >> cChoice;
        std::cin.ignore(256, '\n');

        HandleChoice(cChoice);

        if (cChoice != '7')
        {
            std::cout << "\n";
            CentreText("Press Enter to continue...");
            std::cin.get();
        }
    }
}
// Print the main menu
void InventoryMenu::DisplayMenu() const
{
    CentreText("===========================================================");
    std::cout << std::endl;

    CentreText("Christian's inventory system!");
    std::cout << std::endl;

    CentreText("===========================================================");
    std::cout << std::endl;

    CentreText("Please load an inventory file to perform actions");
    std::cout << std::endl;

    CentreText("-----------------------------------------------------------");
    std::cout << std::endl;

    CentreText("1. Add Item | 2. Delete Item | 3. Edit Item");
    std::cout << std::endl;

    CentreText("-----------------------------------------------------------");
    std::cout << std::endl;

    CentreText("| 4. Load Inventory | 5. Save Inventory |");
    std::cout << std::endl;
    CentreText("| 6. Sort Inventory | 7. Exit           |");
    std::cout << std::endl;

    CentreText("===========================================================");
    std::cout << std::endl << std::endl;
}

// Switch statement for our menu options
void InventoryMenu::HandleChoice(char cChoice)
{
    switch (cChoice)
    {
    case '1':
        ProcessAddItem();
        break;

    case '2':
        ProcessDeleteItem();
        break;

    case '3':
        ProcessEditItem();
        break;

    case '4':
        ProcessLoadFile();
        break;

    case '5':
        ProcessSaveFile();
        break;

    case '6':
        ProcessSort();
        break;

    case '7':
        m_bIsRunning = false;
        CentreText("Exiting program...");
        std::cout << std::endl;
        break;

    default:
        CentreText("Invalid menu choice.");
        std::cout << std::endl;
        break;
    }
}

void InventoryMenu::ProcessDisplay()
{
    const int tableWidth = 60;

    if (m_inventoryList.GetCount() == 0)
    {
        CentreText("Inventory is empty");
        std::cout << std::endl;
        return;
    }

    // Calculate padding once for this function
    int iPadding = (100 - tableWidth) / 2;
    if (iPadding < 0) iPadding = 0;

    std::string pad(iPadding, ' ');

    // Header
    std::cout << pad << std::left
        << std::setw(25) << "NAME"
        << std::setw(15) << "TYPE"
        << std::setw(10) << "PRICE"
        << std::setw(10) << "QTY" << std::endl;

    std::cout << pad << std::string(tableWidth, '-') << std::endl;

    Node* pCurrent = m_inventoryList.GetNodeAtIndex(0);
    while (pCurrent != nullptr)
    {
        const Item& item = pCurrent->GetItem();

        std::cout << pad << std::left
            << std::setw(25) << item.GetName()
            << std::setw(15) << Item::ItemTypeToString(item.GetItemType())
            << "$" << std::setw(9) << std::fixed << std::setprecision(2) << item.GetPrice()
            << std::setw(10) << item.GetQuantity() << std::endl;

        pCurrent = pCurrent->GetNext();
    }

    std::cout << pad << std::string(tableWidth, '-') << std::endl;
}

void InventoryMenu::ProcessSort()
{
    if (m_inventoryList.IsEmpty())
    {
        CentreText("No inventory data loaded. Please load a file first.");
        std::cout << std::endl;
        return;
    }

    char cFieldChoice;
    char cOrderChoice;

    CentreText("Sort by: 1.Name  2.Type  3.Price  4.Quantity : ");
    std::cin >> cFieldChoice;
    std::cin.ignore(256, '\n');

    CentreText("Order: 1.Ascending  2.Descending : ");
    std::cin >> cOrderChoice;
    std::cin.ignore(256, '\n');

    bool bValidChoice = true;

    switch (cFieldChoice)
    {
    case '1':
        if (cOrderChoice == '1')
        {
            m_inventoryList.QuickSortByNameAscending();
        }
        else if (cOrderChoice == '2')
        {
            m_inventoryList.QuickSortByNameDescending();
        }
        else
        {
            bValidChoice = false;
        }
        break;

    case '2':
        if (cOrderChoice == '1')
        {
            m_inventoryList.QuickSortByTypeAscending();
        }
        else if (cOrderChoice == '2')
        {
            m_inventoryList.QuickSortByTypeDescending();
        }
        else
        {
            bValidChoice = false;
        }
        break;

    case '3':
        if (cOrderChoice == '1')
        {
            m_inventoryList.QuickSortByPriceAscending();
        }
        else if (cOrderChoice == '2')
        {
            m_inventoryList.QuickSortByPriceDescending();
        }
        else
        {
            bValidChoice = false;
        }
        break;

    case '4':
        if (cOrderChoice == '1')
        {
            m_inventoryList.QuickSortByQuantityAscending();
        }
        else if (cOrderChoice == '2')
        {
            m_inventoryList.QuickSortByQuantityDescending();
        }
        else
        {
            bValidChoice = false;
        }
        break;

    default:
        bValidChoice = false;
        break;
    }

    if (bValidChoice)
    {
        CentreText("Inventory sorted successfully.");
        std::cout << std::endl;
    }
    else
    {
        CentreText("Invalid sort selection.");
        std::cout << std::endl;
    }
}

// Collect item data here in the menu, then pass a finished Item into the list
void InventoryMenu::ProcessAddItem()
{
    std::string strName;
    std::string strTypeInput;
    ItemType eItemType;
    float fPrice;
    int iQuantity;
    int iIndex;

    if (m_inventoryList.IsEmpty())
    {
        CentreText("No inventory data loaded. Please load a file first.");
        std::cout << std::endl;
        return;
    }

    CentreText("Enter item name: ");
    std::getline(std::cin, strName);

    do
    {
        CentreText("Enter item type (Weapon, Armor, Consumable, Utility): ");
        std::getline(std::cin, strTypeInput);

        eItemType = Item::StringToItemType(strTypeInput);

        if (eItemType == UNKNOWN)
        {
            CentreText("Invalid item type. Try again.");
            std::cout << std::endl;
        }

    } while (eItemType == UNKNOWN);

    do
    {
        CentreText("Enter item price: ");
        std::cin >> fPrice;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(256, '\n');
            CentreText("Invalid price. Try again.");
            std::cout << std::endl;
            fPrice = -1.0f;
            continue;
        }

        std::cin.ignore(256, '\n');

        if (fPrice < 0.0f)
        {
            CentreText("Price cannot be negative. Try again.");
            std::cout << std::endl;
        }

    } while (fPrice < 0.0f);

    do
    {
        CentreText("Enter item quantity: ");
        std::cin >> iQuantity;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(256, '\n');
            CentreText("Invalid quantity. Try again.");
            std::cout << std::endl;
            iQuantity = -1;
            continue;
        }

        std::cin.ignore(256, '\n');

        if (iQuantity < 0)
        {
            CentreText("Quantity cannot be negative. Try again.");
            std::cout << std::endl;
        }

    } while (iQuantity < 0);

    do
    {
        CentreText("Enter index to insert at: ");
        std::cin >> iIndex;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(256, '\n');
            CentreText("Invalid index. Try again.");
            std::cout << std::endl;
            iIndex = -1;
            continue;
        }

        std::cin.ignore(256, '\n');

        if (iIndex < 0 || iIndex > m_inventoryList.GetCount())
        {
            CentreText("Index out of range. Try again.");
            std::cout << std::endl;
        }

    } while (iIndex < 0 || iIndex > m_inventoryList.GetCount());

    Item newItem(strName, eItemType, fPrice, iQuantity);

    if (m_inventoryList.AddAtIndex(newItem, iIndex))
    {
        CentreText("Item added successfully.");
        std::cout << std::endl;
    }
    else
    {
        CentreText("Failed to add item.");
        std::cout << std::endl;
    }
}

// Removes an item by index or by name
void InventoryMenu::ProcessDeleteItem()
{
    if (m_inventoryList.IsEmpty())
    {
        CentreText("No inventory data loaded. Please load a file first.");
        std::cout << std::endl;
        return;
    }

    char cDeleteChoice;

    CentreText("Delete by (1) index or (2) name? ");
    std::cin >> cDeleteChoice;
    std::cin.ignore(256, '\n');

    if (cDeleteChoice == '1')
    {
        int iIndex;

        CentreText("Enter index to delete: ");
        std::cin >> iIndex;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(256, '\n');
            CentreText("Invalid index.");
            std::cout << std::endl;
            return;
        }

        std::cin.ignore(256, '\n');

        if (m_inventoryList.RemoveAtIndex(iIndex))
        {
            CentreText("Item removed successfully.");
            std::cout << std::endl;
        }
        else
        {
            CentreText("Failed to remove item. Invalid index.");
            std::cout << std::endl;
        }
    }
    else if (cDeleteChoice == '2')
    {
        std::string strName;

        CentreText("Enter item name to delete: ");
        std::getline(std::cin, strName);

        if (m_inventoryList.RemoveByName(strName))
        {
            CentreText("Item removed successfully.");
            std::cout << std::endl;
        }
        else
        {
            CentreText("Failed to remove item. Name not found.");
            std::cout << std::endl;
        }
    }
    else
    {
        CentreText("Invalid delete option.");
        std::cout << std::endl;
    }
}

// Build the replacement item here first, then hand it to the list to apply
void InventoryMenu::ProcessEditItem()
{
    if (m_inventoryList.IsEmpty())
    {
        CentreText("No inventory data loaded. Please load a file first.");
        std::cout << std::endl;
        return;
    }

    char cEditChoice;
    bool bSuccess = false;
    int iIndex = -1;
    std::string strTarget;

    CentreText("Edit by (1) index or (2) name? ");
    std::cin >> cEditChoice;
    std::cin.ignore(256, '\n');

    if (cEditChoice == '1')
    {
        do
        {
            CentreText("Enter index to edit: ");
            std::cin >> iIndex;

            if (std::cin.fail())
            {
                std::cin.clear();
                std::cin.ignore(256, '\n');
                CentreText("Invalid index. Try again.");
                std::cout << std::endl;
                iIndex = -1;
                continue;
            }

            std::cin.ignore(256, '\n');

            if (iIndex < 0 || iIndex >= m_inventoryList.GetCount())
            {
                CentreText("Index out of range. Try again.");
                std::cout << std::endl;
            }

        } while (iIndex < 0 || iIndex >= m_inventoryList.GetCount());
    }
    else if (cEditChoice == '2')
    {
        CentreText("Enter name to edit: ");
        std::getline(std::cin, strTarget);

        if (m_inventoryList.FindNodeByName(strTarget) == nullptr)
        {
            CentreText("Update failed. Item not found.");
            std::cout << std::endl;
            return;
        }
    }
    else
    {
        CentreText("Invalid edit option.");
        std::cout << std::endl;
        return;
    }

    std::string strNewName;
    std::string strTypeInput;
    ItemType eItemType;
    float fNewPrice;
    int iNewQuantity;

    CentreText("Enter new item name: ");
    std::getline(std::cin, strNewName);

    do
    {
        CentreText("Enter new item type (Weapon, Armor, Consumable, Utility): ");
        std::getline(std::cin, strTypeInput);

        eItemType = Item::StringToItemType(strTypeInput);

        if (eItemType == UNKNOWN)
        {
            CentreText("Invalid item type. Try again.");
            std::cout << std::endl;
        }

    } while (eItemType == UNKNOWN);

    do
    {
        CentreText("Enter new price: ");
        std::cin >> fNewPrice;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(256, '\n');
            CentreText("Invalid price. Try again.");
            std::cout << std::endl;
            fNewPrice = -1.0f;
            continue;
        }

        std::cin.ignore(256, '\n');

        if (fNewPrice < 0.0f)
        {
            CentreText("Price cannot be negative. Try again.");
            std::cout << std::endl;
        }

    } while (fNewPrice < 0.0f);

    do
    {
        CentreText("Enter new quantity: ");
        std::cin >> iNewQuantity;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(256, '\n');
            CentreText("Invalid quantity. Try again.");
            std::cout << std::endl;
            iNewQuantity = -1;
            continue;
        }

        std::cin.ignore(256, '\n');

        if (iNewQuantity < 0)
        {
            CentreText("Quantity cannot be negative. Try again.");
            std::cout << std::endl;
        }

    } while (iNewQuantity < 0);

    Item updatedData(strNewName, eItemType, fNewPrice, iNewQuantity);

    if (cEditChoice == '1')
    {
        bSuccess = m_inventoryList.UpdateItemAtIndex(iIndex, updatedData);
    }
    else
    {
        bSuccess = m_inventoryList.UpdateItemByName(strTarget, updatedData);
    }

    if (bSuccess)
    {
        CentreText("Update successful!");
        std::cout << std::endl;
    }
    else
    {
        CentreText("Update failed. Item not found.");
        std::cout << std::endl;
    }
}

// Loads the inventory from a file path entered by the user
void InventoryMenu::ProcessLoadFile()
{
    std::string strFilePath;

    CentreText("Press Enter to load 'inventory.txt' from project root, or type in your file path: ");
    std::getline(std::cin, strFilePath);

    if (strFilePath.empty())
    {
        strFilePath = "inventory.txt";
    }

    if (InventoryFile::LoadFromFile(strFilePath, m_inventoryList))
    {
        CentreText("Inventory loaded successfully from: " + strFilePath);
        std::cout << std::endl;
    }
    else
    {
        CentreText("Failed to load inventory file at: " + strFilePath);
        std::cout << std::endl;
    }
}

// Saves the current inventory to a file path entered by the user
void InventoryMenu::ProcessSaveFile()
{
    if (m_inventoryList.IsEmpty())
    {
        CentreText("No inventory data to save. Please load or add items first.");
        std::cout << std::endl;
        return;
    }

    std::string strFilePath;

    CentreText("Press Enter to save 'inventory.txt' from project root, or type in your file path: ");
    std::getline(std::cin, strFilePath);

    if (strFilePath.empty())
    {
        strFilePath = "inventory.txt";
    }

    if (InventoryFile::SaveToFile(strFilePath, m_inventoryList))
    {
        CentreText("Inventory saved successfully to: " + strFilePath);
        std::cout << std::endl;
    }
    else
    {
        CentreText("Failed to save inventory file at: " + strFilePath);
        std::cout << std::endl;
    }
}