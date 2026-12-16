#include <cstdint>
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

std::string normalizeAddress(const std::string& address)
{
    size_t beginDomain = 0;
    const size_t protocolPos = address.find("://");
    if(protocolPos != std::string::npos)
        beginDomain = protocolPos + 3;

    size_t endDomain = address.find_first_of("/#?", beginDomain);
    if(endDomain == std::string::npos) endDomain = address.size();

    return address.substr(beginDomain, endDomain - beginDomain);
}

void appendField(std::string& out, const std::string& field)
{
    out += std::to_string(field.size());
    out += "|";
    out += field;
}

std::string buildInput(const std::string& magic, const std::string& address, const std::string& username)
{
    std::string combined;
    appendField(combined, magic);
    appendField(combined, address);
    appendField(combined, username);

    return combined;
}

std::string trim(const std::string& s)
{
    const std::size_t start = s.find_first_not_of(" \t\r\n");
    if(start == std::string::npos)
    {
        return "";
    }
    const std::size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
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

    magic = trim(magic);
    siteAddress = trim(siteAddress);
    username = trim(username);

    std::string inputString = buildInput(magic, siteAddress, username);

    

    printf("Press ENTER key to exit");
    std::cin.get();

    return 0;
}