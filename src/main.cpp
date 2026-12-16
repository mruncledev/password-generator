#include <cstdint>
#include <cstdio>
#include <openssl/evp.h>
#include <iostream>
#include <string>
#include <windows.h>
#include <vector>

std::vector<uint8_t> deriveBytes(const std::string& magic, const std::string& salt, const std::size_t outLen = 32, const int iterations = 600000)
{
    std::vector<uint8_t> out(outLen);

    const int ok = PKCS5_PBKDF2_HMAC(magic.data(), static_cast<int>(magic.size()),
                               reinterpret_cast<const unsigned char*>(salt.data()), static_cast<int>(salt.size()),
                               iterations, EVP_sha256(), static_cast<int>(out.size()), out.data());

    if(ok != 1)
    {
        throw std::runtime_error("PBKDF2 failed");
    }

    return out;
}

std::string bytesToPassword(const std::vector<uint8_t>& bytes, const std::size_t length = 20)
{
    static const std::string lower = "abcdefghijklmnopqrstuvwxyz";
    static const std::string upper = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    static const std::string digits = "0123456789";
    static const std::string symbols = "!@#$%^&*()-_=+[]{}?";
    static const std::string all = lower + upper + digits + symbols;

    if (length < 4 || bytes.size() < length * 2)
    {
        throw std::invalid_argument("Invalid length or insufficient derived bytes");
    }

    std::string pwd;
    pwd.reserve(length);

    pwd.push_back(lower[bytes[0] % lower.size()]);
    pwd.push_back(upper[bytes[1] % upper.size()]);
    pwd.push_back(digits[bytes[2] % digits.size()]);
    pwd.push_back(symbols[bytes[3] % symbols.size()]);

    for (std::size_t i = 4; i < length; ++i)
    {
        pwd.push_back(all[bytes[i] % all.size()]);
    }

    for (std::size_t i = length - 1; i > 0; --i)
    {
        const std::size_t j = bytes[length + i] % (i + 1);
        std::swap(pwd[i], pwd[j]);
    }

    return pwd;
}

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

std::string buildSalt(const std::string& address, const std::string& username)
{
    std::string salt;
    appendField(salt, "v1");
    appendField(salt, address);
    appendField(salt, username);

    return salt;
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
    siteAddress = normalizeAddress(trim(siteAddress));
    username = trim(username);

    std::string salt = buildSalt(siteAddress, username);
    const std::vector<std::uint8_t> derived = deriveBytes(magic, salt, 64);
    const std::string password = bytesToPassword(derived, 20);

    printf("PASSWORD: %s\n", password.c_str());

    printf("Press ENTER key to exit");
    std::cin.get();

    return 0;
}