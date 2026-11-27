/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : main.cpp
Description : Entry point of the application. Initializes the console and runs the InventoryMenu loop.
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "InventoryMenu.h"

int main()
{
    InventoryMenu inventoryMenu;
    inventoryMenu.SetupConsole();
    inventoryMenu.CentreConsole();
    inventoryMenu.Run();
    return 0;
}