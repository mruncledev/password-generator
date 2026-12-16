#include <cstdio>
#include <iostream>
#include <string>
#include <windows.h>

void readInputs(std::string& magic, std::string& siteAddress, std::string& username)
{
    printf("ENTER YOUR SECRET CODE: ");
    std::getline(std::cin, magic);

    printf("ENTER SITE ADDRESS: ");
    std::getline(std::cin, siteAddress);

    printf("ENTER USERNAME OR EMAIL: ");
    std::getline(std::cin, username);
}

int main(int argc, char** argv)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    SetConsoleTitleW(L"Password Generator");

    const std::string banner;

    printf(banner.c_str());

    printf("\n");

    std::string magic;
    std::string siteAddress;
    std::string username;

    readInputs(magic, siteAddress, username);

    printf("Press ENTER key to exit");
    std::cin.get();

    return 0;
}